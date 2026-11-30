#include "Game/MapObj/CoinRotater.h"
#include "Game/Scene/SceneObjFactory.h"
#include "al/Scene/SceneObjHolder.h"

CoinRotater::CoinRotater()
    : LiveActor("コイン回転管理")
{
}

const char* CoinRotater::getSceneObjName() const
{
    return "コインローテータ";
}

// Stub: original behavior unknown, called during actor initialization
static void initCoinRotaterAfterPlacement(al::LiveActor* /*actor*/, const al::ActorInitInfo& /*info*/) { }

void CoinRotater::initAfterPlacementSceneObj(const al::ActorInitInfo& info)
{
    initCoinRotaterAfterPlacement(this, info);
    makeActorAppeared();
}

void CoinRotater::movement() { }

namespace rp {

void createCoinRotater()
{
    al::createSceneObj(SceneObjType_CoinRotater);
}

float getCoinRotateY()
{
    CoinRotater* rotater = static_cast<CoinRotater*>(al::getSceneObj(SceneObjType_CoinRotater));
    return rotater->getRotateY();
}

} // namespace rp
