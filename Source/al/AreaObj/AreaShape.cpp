#include "al/AreaObj/AreaShape.h"

namespace al {

AreaShape::AreaShape()
    : mBaseMtxPtr(nullptr)
    , mScale(sead::Vector3f(1, 1, 1))
{
}

/* TODO: Move this to header */
void AreaShape::setScale(const sead::Vector3f& scale)
{
    mScale = scale;
}

bool AreaShape::calcLocalPos(sead::Vector3f* out, const sead::Vector3f& trans) const { return false; }

} // namespace al
