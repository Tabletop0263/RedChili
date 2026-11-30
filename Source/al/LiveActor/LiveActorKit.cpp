#include "al/LiveActor/LiveActorKit.h"
#include "Game/System/Application.h"
#include "al/Functor/FunctorV0F.h"

namespace al {

LiveActorKit::LiveActorKit(int groupBufSize)
    : mAllActorsBufferSize(groupBufSize)
    , mExecuteDirector(nullptr)
    , mEffectSystem(nullptr)
    , _C(nullptr)
    , _10(nullptr)
    , mFogDirector(nullptr)
    , _18(nullptr)
    , _1C(nullptr)
    , _20(nullptr)
    , mClippingDirector(nullptr)
    , mCollisionDirector(nullptr)
    , mHitSensorDirector(nullptr)
    , _30(nullptr)
    , _34(nullptr)
    , _38(nullptr)
    , mAllActors(nullptr)
    , _40(nullptr)
{
    mAllActors = new LiveActorGroup("全てのアクター", mAllActorsBufferSize);
}

// Stub: original behavior unknown
static void liveActorKitUnkFunc1() { }
// Stub: original behavior unknown
static void liveActorKitUnkFunc2() { }

// Stub: original behavior unknown
static void liveActorKitRegisterFunc(const char* /*name*/, const FunctorV0F& /*func*/) { }

void LiveActorKit::endInit()
{
    liveActorKitRegisterFunc("プレイヤー影ボリュームのフィル", FunctorV0F(liveActorKitUnkFunc1));
    liveActorKitRegisterFunc("影ボリュームのフィル", FunctorV0F(liveActorKitUnkFunc2));
    mEffectSystem->startScene();
    mExecuteDirector->createExecutorListTable();
    mCollisionDirector->endInit();
    mFogDirector->endInit();
    mClippingDirector->endInit();
    sead::PtrArray<LiveActor> actors = mAllActors->getArray<LiveActor>();
    for (int i = 0; i < actors.size(); i++)
        actors[i]->initAfterPlacement();
}

void initLiveActorKit(LiveActorKit* kit)
{
    al::getApplication()->mLiveActorKit = kit;
}

LiveActorKit* getLiveActorKit()
{
    return al::getApplication()->mLiveActorKit;
}

} // namespace al
