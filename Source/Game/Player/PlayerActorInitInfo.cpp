#include "Game/Player/PlayerActorInitInfo.h"
#include "Game/Player/PlayerInitFunc.h"

PlayerActorInitInfo::PlayerActorInitInfo()
    : mModelInfo(PlayerInitFunc::getModelInfo())
    , mAnimInfo(PlayerInitFunc::getAnimInfo())
    , _8(PlayerInitFunc::unkFunc00260620())
{
}
