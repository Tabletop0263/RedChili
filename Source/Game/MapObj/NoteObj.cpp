#include "Game/MapObj/NoteObj.h"
#include "Game/MapObj/CoinRotater.h"
#include "al/LiveActor/ActorInitUtil.h"
#include "al/LiveActor/ActorPoseKeeper.h"
#include "al/LiveActor/LiveActorFunction.h"
#include "al/Placement/PlacementFunction.h"
#include "al/Scene/SceneObjHolder.h"

NoteObj::NoteObj(const char* name)
    : MapObjActor(name)
    , mStartQuat(sead::Quatf::unit)
    , _70(false)
    , _71(true)
    , _74(-1)
    , _78(sead::Vector3f::zero)
    , mGenerator(nullptr)
{
    rp::createCoinRotater();
}

NoteObj::NoteObj(NoteObjGenerator* generator)
    : MapObjActor("音符オブジェ")
    , mStartQuat(sead::Quatf::unit)
    , _70(false)
    , _71(true)
    , _74(-1)
    , _78(sead::Vector3f::zero)
    , mGenerator(generator)
{
    rp::createCoinRotater();
}

// Stub: matrix connector, original behavior unknown
void noteObjMtxConnector(al::LiveActor* /*actor*/, float /*f*/, int /*i*/) { }

static const char* sNoteObjArchive = "NoteObj";

void NoteObj::init(const al::ActorInitInfo& info)
{
    if (al::isPlaced(info)) {
        al::initActorWithArchiveName(this, info, sNoteObjArchive);
        mStartQuat = al::getQuat(this);
        noteObjMtxConnector(this, 70.0f, 1);
        _78 = al::getTrans(this);
        al::invalidateClipping(this);
    }
    al::initActorWithArchiveNameNoPlacementInfo(this, info, sNoteObjArchive);
    makeActorDead();
}

void NoteObj::initAfterPlacement() { }

unsigned int NoteObj::receiveMsg(unsigned int, al::HitSensor*, al::HitSensor*) { return 0; }

void NoteObj::control()
{
    if (!_71)
        al::addVelocityToGravity(this, 0.5);
    al::rotateQuatYDirDegree(this, mStartQuat, rp::getCoinRotateY());
}
