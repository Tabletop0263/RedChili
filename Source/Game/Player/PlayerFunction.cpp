#include "Game/Player/PlayerFunction.h"
#include "Game/System/Application.h"
#include "armcc_compat.h"

namespace rp {

ARMCC_NO_INLINE
// linker shenanigans
PlayerActor* getPlayerActor()
{
    return Application::instance()->mPlayerActor;
}

const sead::Vector3f& getPlayerPos()
{
    return al::getTrans(getPlayerActor());
}

} // namespace rp
