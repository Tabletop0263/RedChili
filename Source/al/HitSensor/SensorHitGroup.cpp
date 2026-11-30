#include "al/HitSensor/SensorHitGroup.h"

namespace al
{

SensorHitGroup::SensorHitGroup(int, const char* name /* unused */)
{
}

void SensorHitGroup::add(HitSensor *sensor)
{
    mSensors.pushBack(sensor);
}

} // namespace al
