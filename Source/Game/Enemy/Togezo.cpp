#include "Game/Enemy/Togezo.h"
#include "Game/Player/PlayerFunction.h"
#include "al/LiveActor/ActorInitUtil.h"
#include "al/LiveActor/ActorPoseKeeper.h"
#include "al/LiveActor/LiveActorFunction.h"
#include "al/Nerve/NerveFunction.h"
#include "al/Nerve/NerveStateBase.h"
#include "Game/Enemy/WalkerStateWander.h"
#include "Game/Enemy/EnemyStateBlowDown.h"
#include "Game/Enemy/WalkerStateChaseParam.h"
#include "Game/Enemy/WalkerStateWanderParam.h"

namespace NrvTogezo {

NERVE_DEF(Togezo, Wander);
NERVE_DEF(Togezo, Turn);
NERVE_DEF(Togezo, Search);
NERVE_DEF(Togezo, Chase);
NERVE_DEF(Togezo, Attack);
NERVE_DEF(Togezo, BlowDown);

} // namespace NrvTogezo

static WalkerStateParam split(sTogezoWalkerStateParam)(4.0, 0.98, 0.85, 250.0, 700.0, 180.0, 70.0, 150.0);
static WalkerStateWanderParam split(sTogezoWalkerStateWanderParam)(30, 90, 0.7, 4.0, 10.0, "Walk", "Wait");
static WalkerStateChaseParam split(sTogezoWalkerStateChaseParam)(false, true, 1.3, 30.0, 150.0, 3.0, 20.0, "Run", "Wait");

Togezo::Togezo(const sead::SafeString& name)
    : MapObjActor(name)
    , mWanderState(nullptr)
    , mChaseState(nullptr)
    , mBlowDownState(nullptr)
{
}

// Stub: inits al::Collider->_4, original behavior unknown
static void togezoInitCollider(al::LiveActor* /*actor*/, const char* /*name*/) { }

// Stub: original behavior unknown
static void togezoInitState(al::LiveActor* /*actor*/, const al::ActorInitInfo& /*info*/, int /*i*/) { }

void Togezo::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "Togezo");
    togezoInitCollider(this, "�ړ�����");
    togezoInitState(this, info, 1);
    al::initNerve(this, &NrvTogezo::Wander, 3);
    mWanderState = new WalkerStateWander(this, al::getFrontPtr(this), &sTogezoWalkerStateParam, &sTogezoWalkerStateWanderParam);
    mChaseState = new WalkerStateChase(this, al::getFrontPtr(this), &sTogezoWalkerStateParam, &sTogezoWalkerStateChaseParam, false);
    mBlowDownState = new EnemyStateBlowDown(this, nullptr, nullptr, 0);
    al::initNerveState(this, mWanderState, &NrvTogezo::Wander, "[State] �p�j");
    al::initNerveState(this, mChaseState, &NrvTogezo::Chase, "[State] �ǂ�����");
    al::initNerveState(this, mBlowDownState, &NrvTogezo::BlowDown, "[State] ������ю�");
    makeActorAppeared();
}

// Stub: original behavior unknown
static bool togezoUnkBool1() { return false; }

// Stub: original behavior unknown
static bool togezoUnkBool2(al::LiveActor* /*actor*/, const sead::Vector3f& /*vec*/, const WalkerStateParam* /*param*/) { return false; }

void Togezo::exeWander()
{
    al::updateNerveState(this);
    if (!togezoUnkBool1() && togezoUnkBool2(this, al::getFront(this), &sTogezoWalkerStateParam))
        al::setNerve(this, &NrvTogezo::Turn);
}

// Stub: turn check, original behavior unknown
static bool togezoCheckTurn(al::LiveActor* /*actor*/, sead::Vector3f* /*out*/, const sead::Vector3f& /*target*/, float /*dist*/) { return false; }

// Stub: original behavior unknown
static void togezoUpdateMove(Togezo* /*togezo*/, const WalkerStateParam* /*param*/) { }


void Togezo::exeTurn()
{
    if (al::isFirstStep(this))
        al::startAction(this, "Turn");
    togezoUpdateMove(this, &sTogezoWalkerStateParam);
    if (togezoUnkBool1()) {
        al::setNerve(this, &NrvTogezo::Wander);
        return;
    }
    if (togezoCheckTurn(this, al::getFrontPtr(this), rp::getPlayerPos(), 6.0f))
        al::setNerve(this, &NrvTogezo::Search);
}

void Togezo::exeSearch()
{
    if (al::isFirstStep(this))
        al::startAction(this, "Search");
    togezoUpdateMove(this, &sTogezoWalkerStateParam);
    togezoCheckTurn(this, al::getFrontPtr(this), rp::getPlayerPos(), 6.0f);
    if (al::isActionEnd(this)) {
        if (togezoUnkBool1())
            al::setNerve(this, &NrvTogezo::Wander);
        else
            al::setNerve(this, &NrvTogezo::Chase);
    }
}

// Stub: original behavior unknown
static bool togezoWanderCheck(WalkerStateWander* /*wander*/, const sead::Vector3f& /*trans*/) { return false; }


void Togezo::exeChase()
{
    if (al::updateNerveStateAndNextNerve(this, &NrvTogezo::Wander))
        togezoWanderCheck(mWanderState, al::getTrans(this));
}

void Togezo::exeAttack()
{
    if (al::isFirstStep(this)) {
        al::startAction(this, "AttackSuccess");
        togezoUpdateMove(this, &sTogezoWalkerStateParam);
    }
    if (al::isActionEnd(this))
        al::setNerve(this, &NrvTogezo::Wander);
}

// Stub: original behavior unknown
static void togezoBlowDownEnd(Togezo* /*togezo*/, const EnemyStateBlowDown* /*state*/) { }


void Togezo::exeBlowDown()
{
    if (al::updateNerveState(this)) {
        togezoBlowDownEnd(this, mBlowDownState);
        kill();
    }
}

// Stub: original behavior unknown
static void togezoUnkFunc() { }

WalkerStateWander::WalkerStateWander(al::LiveActor*, sead::Vector3f*, const WalkerStateParam*, const WalkerStateWanderParam*)
    : al::ActorStateBase("WalkerStateWander", nullptr) { }
EnemyStateBlowDown::EnemyStateBlowDown(al::LiveActor*, EnemyStateBlowDownParam*, const char*, int)
    : al::ActorStateBase("EnemyStateBlowDown", nullptr) { }
WalkerStateChaseParam::WalkerStateChaseParam(bool, bool, float, float, float, float, float, const char*, const char*) { }
WalkerStateWanderParam::WalkerStateWanderParam(int, int, float, float, float, const char*, const char*) { }
void al::initNerveState(al::IUseNerve*, al::NerveStateBase*, const al::Nerve*, const char*) { }
