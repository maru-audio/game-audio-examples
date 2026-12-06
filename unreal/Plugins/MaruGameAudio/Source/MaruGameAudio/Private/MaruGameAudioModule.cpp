#include "Modules/ModuleManager.h"
#include "Containers/Ticker.h"
#include "MaruGameRenderLease.hpp"

namespace maru_unreal_game
{
RetirementPool& retirementPool()
{
    check(IsInGameThread());
    // Intentionally retained until process exit if the engine still owns a
    // generator during final shutdown. Never release DSP on a render thread.
    static RetirementPool* Pool = new RetirementPool;
    return *Pool;
}
}

class FMaruGameAudioModule final : public IModuleInterface
{
public:
    virtual void StartupModule() override
    {
        maru_unreal_game::retirementPool();
        Ticker = FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([](float)
        {
            if (IsInGameThread()) maru_unreal_game::retirementPool().collect();
            return true;
        }));
    }
    virtual void ShutdownModule() override
    {
        FTSTicker::RemoveTicker(Ticker);
        if (IsInGameThread())
        {
            auto& Pool = maru_unreal_game::retirementPool();
            Pool.closeAll();
            if (Pool.retained())
                UE_LOG(LogTemp, Warning, TEXT("Maru Game Audio retains %u native leases at shutdown; engine generators have not retired. Forced module unload is unsupported."), Pool.retained());
        }
    }
    // Live module unload cannot invalidate retained generator code/library.
    virtual bool SupportsDynamicReloading() override { return false; }
private:
    FTSTicker::FDelegateHandle Ticker;
};
IMPLEMENT_MODULE(FMaruGameAudioModule, MaruGameAudio)
