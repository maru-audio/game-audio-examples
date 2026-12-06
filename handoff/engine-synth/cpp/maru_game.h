#pragma once
#include <stdint.h>
#if defined(_WIN32)
#define MARU_GAME_API __declspec(dllexport)
#else
#define MARU_GAME_API __attribute__((visibility("default")))
#endif
#ifdef __cplusplus
extern "C" {
#endif
// Bumped on any incompatible change to this interface; maru_game_abi_version()
// returns it.
#define MARU_GAME_ABI_VERSION 1
typedef struct MaruGame MaruGame;
// One library per project and platform contains every module the project uses.
// Module-indexed calls address any of them; the unindexed metadata and create
// calls address module 0. Instances remember their module.
MARU_GAME_API uint32_t maru_game_abi_version(void);
MARU_GAME_API uint32_t maru_game_module_count(void);
MARU_GAME_API const char* maru_game_module_id_at(uint32_t module);
MARU_GAME_API int32_t maru_game_find_module(const char* module_id);
MARU_GAME_API uint32_t maru_game_module_parameter_count(uint32_t module);
MARU_GAME_API uint32_t maru_game_module_input_channels(uint32_t module);
MARU_GAME_API const char* maru_game_module_parameter_path(uint32_t module, uint32_t index);
MARU_GAME_API int32_t maru_game_module_parameter_index(uint32_t module, const char* path);
MARU_GAME_API MaruGame* maru_game_module_create(uint32_t module, double sample_rate);
MARU_GAME_API const char* maru_game_module_id(void);
MARU_GAME_API uint32_t maru_game_parameter_count(void);
MARU_GAME_API const char* maru_game_parameter_path(uint32_t index);
MARU_GAME_API int32_t maru_game_parameter_index(const char* path);
// Lifecycle: control thread, with ALL calls on this instance quiescent.
MARU_GAME_API MaruGame* maru_game_create(double sample_rate);
MARU_GAME_API void maru_game_destroy(MaruGame* instance);
MARU_GAME_API int32_t maru_game_reset(MaruGame* instance);
// Physical canonical units, including enum indices. One control-thread writer.
MARU_GAME_API int32_t maru_game_set(MaruGame* instance, uint32_t index, double value);
MARU_GAME_API double maru_game_get(MaruGame* instance, uint32_t index);
// Rendered sample clock, not wall time. Overlapping pitches use module semantics.
MARU_GAME_API uint64_t maru_game_frame(MaruGame* instance);
// Schedules a note-on/off pair atomically; returns 0 on invalid input/full queue.
// frame may be in the past; late events apply at the next span and are counted.
MARU_GAME_API int32_t maru_game_note(MaruGame* instance, uint32_t note,
  double velocity, uint64_t frame, uint32_t duration_frames);
MARU_GAME_API uint64_t maru_game_late_events(MaruGame* instance);
// One audio-thread caller. Stereo interleaved. Sources accept null input.
// Effects require stereo input. In-place buffers work; partial overlap does not.
// Failures clear the complete output. No allocation, logging, locks or host API.
MARU_GAME_API int32_t maru_game_process(MaruGame* instance,
  const float* input, float* output, uint32_t frames);
#ifdef __cplusplus
}
#endif
