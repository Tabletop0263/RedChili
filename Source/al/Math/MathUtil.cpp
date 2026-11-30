#include "al/Math/MathUtil.h"

namespace al {

bool isNearZero(float value, float range)
{
    return (value < 0 ? -value : value) < range;
}

void preScaleMtx(sead::Matrix34f* out, const sead::Vector3f&) { }

} // namespace al
