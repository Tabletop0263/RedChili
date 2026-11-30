#include "al/Math/MathUtil.h"

#include <sead/math/seadMatrix.h>
#include <sead/math/seadVector.h>

namespace al {

bool isNearZero(float value, float range)
{
    return (value < 0 ? -value : value) < range;
}

void preScaleMtx(sead::Matrix34f* out, const sead::Vector3f&) { }

} // namespace al
