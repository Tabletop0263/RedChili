#include "al/Collision/CollisionUtil.h"
#include "al/LiveActor/LiveActor.h"

namespace al {

bool isCollidedGround(const LiveActor* actor)
{
    return actor->getCollider()->getGroundDistance() >= 0;
}

bool isCollided(const LiveActor*) { return false; }

void syncCollisionMtx(LiveActor*, const sead::Matrix34f*) { }

} // namespace al
