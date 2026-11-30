#include "Game/Enemy/Fugumannen.h"
#include "Game/Enemy/EnemyStateBlowDown.h"
#include "al/LiveActor/ActorInitUtil.h"
#include "al/LiveActor/HitSensorFunction.h"
#include "al/LiveActor/LiveActorFunction.h"
#include "al/LiveActor/SensorMsg.h"
#include "al/Nerve/Nerve.h"
#include "al/Nerve/NerveFunction.h"
#include "al/Placement/PlacementFunction.h"
#include "al/Rail/RailFunction.h"

namespace NrvFugumannen {

NERVE_DEF(Fugumannen, Move)
NERVE_DEF(Fugumannen, Move2)
NERVE_DEF(Fugumannen, BlowDown)

} // namespace NrvFugumannen

Fugumannen::Fugumannen(const sead::SafeString& name)
    : MapObjActor(name)
    , mRailMoveSpeed(10.0)
    , mStateBlowDown(nullptr)
{
}

// Stub: original behavior unknown
static void fugumannenUnk1(al::LiveActor* /*actor*/, const al::ActorInitInfo& /*info*/, int /*i*/) { }

// Stub: original behavior unknown
static void fugumannenUnk2(al::LiveActor* /*actor*/, const al::ActorInitInfo& /*info*/, int /*i*/) { }


void Fugumannen::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    al::tryGetArg0(&mRailMoveSpeed, info);
    if (al::isExistRail(info)) {
        initRailKeeper(info);
        al::setSyncRailToStart(this);
    }
    al::initNerve(this, &NrvFugumannen::Move, 1);
    mStateBlowDown = new EnemyStateBlowDown(this, nullptr, "SwimBlowDown", 1);
    al::initNerveState(this, mStateBlowDown, &NrvFugumannen::BlowDown, "state:BlowDown");
    al::startAction(this, "SwimWait");
    fugumannenUnk1(this, info, 3);
    fugumannenUnk2(this, info, 3);
    al::offCollide(this);
    makeActorAppeared();
}

void Fugumannen::attackSensor(al::HitSensor* me, al::HitSensor* other)
{
    if (!al::isNerve(this, &NrvFugumannen::BlowDown) && al::isSensorName(me, "Attack")) {
        al::sendMsg41(other, me);
        al::sendMsgEnemyAttack(other, me);
    }
}

// Stub: original behavior unknown
static bool fugumannenReceiveMsg1(u32 /*msg*/, al::HitSensor* /*other*/, al::HitSensor* /*me*/, al::NerveStateBase* /*state*/, const al::Nerve* /*nerve*/) { return false; }

// Stub: original behavior unknown
static bool fugumannenReceiveMsg2(u32 /*msg*/, al::HitSensor* /*other*/, al::HitSensor* /*me*/, al::NerveStateBase* /*state*/) { return false; }


bool Fugumannen::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* me)
{
    if (al::isNerve(this, &NrvFugumannen::BlowDown) || al::isSensorName(me, "Attack"))
        return false;

    bool rv = fugumannenReceiveMsg1(msg, other, me, mStateBlowDown, &NrvFugumannen::BlowDown);
    if (rv) // 💀 ?
        rv = true;

    if (!rv && (rv = al::isMsg9(msg), rv)) {
        fugumannenReceiveMsg2(msg, other, me, mStateBlowDown);
        al::setNerve(this, &NrvFugumannen::BlowDown);
        return true;
    }

    return rv;
}

// Stub: original behavior unknown
static void fugumannenSetDir(al::LiveActor* /*actor*/, const sead::Vector3f& /*dir*/, float /*speed*/) { }


void Fugumannen::exeMove()
{
    al::moveSyncRailTurn(this, mRailMoveSpeed);
    sead::Vector3f railDir = al::getRailDir(this);
    if (!al::isLoopRail(this))
        railDir *= -1;
    fugumannenSetDir(this, railDir, 4.0f);
    if (al::isRailReachedGoal(this))
        al::setNerve(this, &NrvFugumannen::Move2);
}

void Fugumannen::exeMove2()
{
    sead::Vector3f railDir = al::getRailDir(this);
    if (!al::isLoopRail(this))
        railDir *= -1;
    fugumannenSetDir(this, railDir, 4.0f);
    if (al::isGreaterStep(this, 45))
        al::setNerve(this, &NrvFugumannen::Move);
}

// Stub: original behavior unknown
static void fugumannenBlowDownEnd(al::LiveActor* /*actor*/, al::NerveStateBase* /*state*/) { }


void Fugumannen::exeBlowDown()
{
    if (al::updateNerveState(this)) {
        fugumannenBlowDownEnd(this, mStateBlowDown);
        kill();
    }
}
