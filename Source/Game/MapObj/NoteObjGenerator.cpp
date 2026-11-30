#include "Game/MapObj/NoteObjGenerator.h"
#include "Game/MapObj/NoteObj.h"
#include "al/LiveActor/LiveActorFunction.h"
#include "al/Nerve/Nerve.h"
#include "al/Nerve/NerveActionCtrl.h"
#include "al/Nerve/NerveFunction.h"
#include "al/Stage/StageSwitchKeeper.h"

static alNerveFunction::NerveActionCollector sCollector;

namespace NrvNoteObjGenerator {

NERVEACTION_DEF(NoteObjGenerator, Wait)
NERVEACTION_DEF(NoteObjGenerator, Move)
NERVEACTION_DEF(NoteObjGenerator, Disappear)
NERVEACTION_DEF(NoteObjGenerator, Success)

} // namespace NrvNoteObjGenerator

NoteObjGenerator::NoteObjGenerator(const sead::SafeString& name)
    : MapObjActor(name)
    , mNoteObjGroup(nullptr)
    , _64(nullptr)
    , _68(20)
    , _6C(200)
    , _70(nullptr)
    , _74(180)
    , _78(false)
    , _7C(0)
    , _80(nullptr)
    , _84(false)
{
}

// Forward declaration: defined in NoteObj.cpp
void noteObjMtxConnector(al::LiveActor*, float, int);

// Stub: original behavior unknown
static void noteObjUnkFunc() { }

void NoteObjGenerator::exeWait()
{
    if (al::isOnSwitchA(this)) {
        al::invalidateClipping(this);
        al::showModel(this);
        noteObjMtxConnector(this, 70.0f, 1);
        al::startAction(this, "Wait");
        noteObjUnkFunc();
        al::startNerveAction(this, "Move");
    }
}
void NoteObjGenerator::exeSuccess()
{
    if (al::isGreaterEqualStep(this, 12))
        kill();
}

void NoteObjGenerator::exeDisappear() { }
void NoteObjGenerator::exeMove() { }
