#include "al/Rail/Rail.h"

namespace al {

Rail::Rail()
    : _0(0)
    , _4(0)
    , _8(0)
    , _C(0)
    , mIsClosed(false)
{
}

float Rail::getTotalLength() const { return 0.0f; }
float Rail::normalizeLength(float) const { return 0.0f; }
void Rail::calcPosDir(sead::Vector3f*, sead::Vector3f*, float) { }
float Rail::calcNearestRailPosCoord(const sead::Vector3f&, float) { return 0.0f; }

void Rail::init(const ByamlIter&) { }

} // namespace al
