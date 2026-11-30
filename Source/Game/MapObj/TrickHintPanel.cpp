#include "Game/MapObj/TrickHintPanel.h"
#include "al/LiveActor/ActorInitUtil.h"
#include "al/LiveActor/LiveActorFunction.h"
#include "al/LiveActor/SensorMsg.h"
#include "al/Nerve/NerveFunction.h"
#include "al/Nerve/NerveStateBase.h"

namespace NrvTrickHintPanel {

NERVE_DEF(TrickHintPanel, Wait);
NERVE_DEF(TrickHintPanel, On);
NERVE_DEF(TrickHintPanel, nrv3);
NERVE_DEF(TrickHintPanel, Off);

} // namespace NrvTrickHintPanel

TrickHintPanel::TrickHintPanel(const sead::SafeString& name)
    : MapObjActor(name)
    , _96(0)
    , mPlayedSound(false)
{
}

// Stub: original behavior unknown, returns u32
static u32 trickHintPanelUnk1(al::LiveActor* /*actor*/, char* /*str*/) { return 0; }

void TrickHintPanel::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    al::initNerve(this, &NrvTrickHintPanel::Wait, 0);
    _96 = trickHintPanelUnk1(this, "");
    makeActorAppeared();
}

bool TrickHintPanel::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* me)
{
    if (al::isMsgPlayerFloorTouch(msg)) {
        if (al::isNerve(this, &NrvTrickHintPanel::Wait)) {
            al::setNerve(this, &NrvTrickHintPanel::On);
            return true;
        }

        if (al::isNerve(this, &NrvTrickHintPanel::nrv3)) {
            al::setNerve(this, &NrvTrickHintPanel::nrv3);
            return true;
        }
    }
    return false;
}

void TrickHintPanel::exeWait()
{
}

// Stub: original behavior unknown, returns int
static int trickHintPanelUnk2(u32 /*val*/) { return 0; }
// Stub: original behavior unknown, returns int
static int trickHintPanelUnk3(u32 /*val*/) { return 0; }
// Stub: original behavior unknown, returns int
static int trickHintPanelUnk4() { return 0; }

void TrickHintPanel::exeOn()
{
    if (!mPlayedSound) {
        al::startHitReactionStart(this);
        mPlayedSound = true;
    }
    al::startHitReaction(this, "ƒIƒ“"); // "ƒIƒ“" -> On
    trickHintPanelUnk2(_96);
    al::invalidateClipping(this);
    al::setNerve(this, &NrvTrickHintPanel::nrv3);
}

void TrickHintPanel::exenrv3()
{
    if (!trickHintPanelUnk4() || al::isGreaterStep(this, 20)) {
        al::setNerve(this, &NrvTrickHintPanel::Off);
    }
}

void TrickHintPanel::exeOff()
{
    if (trickHintPanelUnk4()) {
        trickHintPanelUnk3(_96);
        al::validateClipping(this);
        al::setNerve(this, &NrvTrickHintPanel::Wait);
    }
}
