#include "Game/Sequence/ProductSequence.h"
#include "Game/Sequence/ProductStateStage.h"
#include "al/Nerve/Nerve.h"
#include "al/Nerve/NerveFunction.h"

namespace NrvProductSequence {

NERVE_DEF(ProductSequence, Title)
NERVE_DEF(ProductSequence, Opening)
NERVE_DEF(ProductSequence, CourseSelect)
NERVE_DEF(ProductSequence, Stage)
NERVE_DEF(ProductSequence, KinopioHouse)
NERVE_DEF(ProductSequence, MysteryBox)
NERVE_DEF(ProductSequence, Ending)
NERVE_DEF(ProductSequence, GameOverRoom)
NERVE_DEF(ProductSequence, Unk1)

} // namespace NrvProductSequence

ProductSequence::ProductSequence(const char* name)
    : Sequence(name)
    , mStageStartParam(nullptr)
    , _14C(nullptr)
    , _150(nullptr)
    , mWipeKeeper(nullptr)
    , _158(nullptr)
    , _15C(nullptr)
    , mStateTitle(nullptr)
    , mStateOpening(nullptr)
    , mStateCourseSelect(nullptr)
    , mStateStage(nullptr)
    , mStateKinopioHouse(nullptr)
    , mStateMysteryBox(nullptr)
    , mStateEnding(nullptr)
    , mStateGameOverRoom(nullptr)
    , _180(nullptr)
    , _184(nullptr)
    , _188(nullptr)
    , _18C(nullptr)
    , _190(nullptr)
{
}

void ProductSequence::init() { } // needed for vtable

// Stub: original behavior unknown
static bool productSeqCheckTitle(const char* /*name*/) { return false; }

void ProductSequence::exeTitle()
{
    if (al::updateNerveState(this)) {
        if (productSeqCheckTitle("オープニング実行"))
            al::setNerve(this, &NrvProductSequence::CourseSelect);
        else
            al::setNerve(this, &NrvProductSequence::Opening);
    }
}

void ProductSequence::exeOpening()
{
    if (al::updateNerveState(this))
        al::setNerve(this, &NrvProductSequence::CourseSelect);
}

void ProductSequence::exeKinopioHouse()
{
    if (al::updateNerveState(this)) {
        mStateCourseSelect->set_10(4);
        al::setNerve(this, &NrvProductSequence::CourseSelect);
    }
}

// Stub: original behavior unknown
static bool productSeqCheckEnding() { return false; }

void ProductSequence::exeEnding()
{
    if (al::updateNerveState(this)) {
        if (productSeqCheckEnding())
            al::setNerve(this, &NrvProductSequence::Unk1);
        else
            al::setNerve(this, &NrvProductSequence::Title);
    }
}

void ProductSequence::update() { }
bool ProductSequence::isDisposable() const { return false; }
void ProductSequence::exeMysteryBox() { }
void ProductSequence::exeCourseSelect() { }
void ProductSequence::exeGameOverRoom() { }
void ProductSequence::exeUnk1() { }
void ProductSequence::exeStage() { }

const char* StageStartParamBase::getStageDataName() { return nullptr; }
int StageStartParamBase::getScenario() { return 0; }
void* StageStartParamBase::getUnk2() { return nullptr; }
void* StageStartParamBase::getUnk3() { return nullptr; }
void* StageStartParamBase::getUnk4() { return nullptr; }
int StageStartParamBase::getUnk5() { return 0; }
void StageStartParamBase::gap() { }
void StageStartParamBase::gap2() { }

const char* ProductStageStartParam::getStageDataName() { return nullptr; }
void* ProductStageStartParam::getUnk2() { return nullptr; }
void* ProductStageStartParam::getUnk3() { return nullptr; }
void* ProductStageStartParam::getUnk4() { return nullptr; }
