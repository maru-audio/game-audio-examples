#pragma once

#include "maru_game.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <memory>

// Shared lifetime only, not a second runtime. The component and its generator
// each retain this lease. The control-thread pool is always the final owner.
namespace maru_unreal_game {
enum class Error : uint32_t {
  None, NotReady, InvalidBuffer, UnsupportedFormat, GeneratorBusy,
  NativeProcessFailed
};

class RenderLease final {
public:
  explicit RenderLease(double sampleRate)
      : sampleRate(sampleRate), native(maru_game_create(sampleRate)) {}
  ~RenderLease() { if (native) maru_game_destroy(native); }
  RenderLease(const RenderLease&) = delete;
  RenderLease& operator=(const RenderLease&) = delete;

  bool ready() const { return native && !closed.load(std::memory_order_acquire); }
  bool isClosed() const { return closed.load(std::memory_order_acquire); }
  void close() { closed.store(true, std::memory_order_release); }
  bool claimGenerator(double rate, int32_t channels) {
    if (!ready()) { error.store(Error::NotReady); return false; }
    if (channels != 2 || !std::isfinite(rate) || rate != sampleRate) {
      error.store(Error::UnsupportedFormat); return false;
    }
    bool expected = false;
    if (!claimed.compare_exchange_strong(expected, true)) {
      error.store(Error::GeneratorBusy); return false;
    }
    error.store(Error::None);
    return true;
  }
  void releaseGenerator() { claimed.store(false, std::memory_order_release); }

  // One audio consumer, no allocation, mutex, UObject, lookup or ref-count work.
  int32_t render(float* output, int32_t samples) {
    if (!output || samples < 0) {
      error.store(Error::InvalidBuffer, std::memory_order_relaxed); return 0;
    }
    if (!ready() || samples % 2 != 0) {
      std::fill_n(output, samples, 0.f);
      if (samples % 2 != 0) error.store(Error::InvalidBuffer, std::memory_order_relaxed);
      return samples;
    }
    if (!maru_game_process(native, nullptr, output, static_cast<uint32_t>(samples / 2))) {
      // The native adapter already silences failure output; keep the seam safe
      // even if a future ABI implementation fails before writing the buffer.
      std::fill_n(output, samples, 0.f);
      failures.fetch_add(1, std::memory_order_relaxed);
      error.store(Error::NativeProcessFailed, std::memory_order_relaxed);
    }
    return samples;
  }

  const double sampleRate;
  MaruGame* const native;
  std::atomic<Error> error{Error::None};
  std::atomic<uint32_t> failures{0};

private:
  std::atomic<bool> closed{false};
  std::atomic<bool> claimed{false};
};

static_assert(std::atomic<bool>::is_always_lock_free);
static_assert(std::atomic<uint32_t>::is_always_lock_free);
static_assert(std::atomic<Error>::is_always_lock_free);

// All pool methods run on one control thread. The pool retains the lease while
// a generator retires on any thread; only collect() releases its final owner.
class RetirementPool final {
public:
  std::shared_ptr<RenderLease> create(double rate) {
    collect();
    for (auto& entry : entries) {
      if (entry) continue;
      auto lease = std::make_shared<RenderLease>(rate);
      if (!lease->ready()) return {};
      entry = lease;
      return lease;
    }
    return {};
  }
  void collect() {
    for (auto& entry : entries)
      if (entry && entry->isClosed() && entry.use_count() == 1) entry.reset();
  }
  void closeAll() {
    for (auto& entry : entries) if (entry) entry->close();
    collect();
  }
  uint32_t retained() const {
    uint32_t count = 0;
    for (const auto& entry : entries) if (entry) ++count;
    return count;
  }
private:
  std::array<std::shared_ptr<RenderLease>, 64> entries{};
};

// The module owns the process-lifetime pool and invokes it on the game thread.
RetirementPool& retirementPool();
} // namespace maru_unreal_game
