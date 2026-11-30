#if defined(__GNUC__) || defined(__clang__)
#define __nop() __asm__ volatile("" ::: "memory")
#else
#define __nop()
#endif

#define STUB(SYMBOL)                                           extern __attribute__((section("stubs"))) void SYMBOL() \
    {                                                              __nop();                                                   __nop();                                                   __nop();                                               } // filled with nops so linker doesnt nop out bl calls to stub functions

STUB(_ZTVN10__cxxabiv117__class_type_infoE) // why
STUB(_ZTVN10__cxxabiv120__si_class_type_infoE)

#undef STUB

// ============================================================================
// Additional stubs needed for linker — safe-default implementations
// These include real headers so stub member functions match the actual class
// ============================================================================

#include "nn/svc/svc_Api.h"

#undef static_assert
#undef nullptr

#include "al/Execute/ExecuteTableHolderUpdate.h"
#include "al/Execute/ExecuteTableHolderDraw.h"
#include "al/Execute/ExecuteRequestKeeper.h"
#include "al/HitSensor/SensorHitGroup.h"
#include "al/Effect/EffectKeeper.h"
#include "al/LiveActor/ActorActionKeeper.h"
#include "al/Collision/Collider.h"
#include "al/HitSensor/HitSensor.h"
#include "al/Clipping/ClippingActorHolder.h"
#include "al/Clipping/ClippingDirector.h"
#include "al/Collision/CollisionDirector.h"
#include "al/Effect/EffectSystem.h"
#include "al/Fog/FogDirector.h"
#include "al/Model/ModelKeeper.h"
#include "nn/math/math_VEC3.h"

#include "al/File/FileFunction.h"
#include "al/LiveActor/LiveActorFunction.h"
#include "al/Se/SeFunction.h"
#include "al/Stage/StageResourceKeeper.h"
#include "al/Factory/ActorFactory.h"
#include "al/LiveActor/ActorInitInfo.h"
#include "al/System/Byaml/ByamlIter.h"
#include "al/System/Byaml/ByamlHeader.h"
#include "al/Util/StringUtil.h"

#include "al/Placement/PlacementFunction.h"

#include <sead/math/seadMatrix.h>
#include <sead/heap/seadExpHeap.h>
#include <sead/controller/seadControllerMgr.h>
#include <sead/prim/seadSafeString.h>

namespace al {
class LiveActor;
class ActorInitInfo;
class IUseStageSwitch;
class FunctorBase;
class ByamlIter;

} // namespace al

namespace alActorSystemFunction {
void removeFromExecutorDraw(al::LiveActor*) { }
}

namespace al {
class ActorSystemFunction;

void ExecuteTableHolderUpdate::init(const ExecuteOrder*, int) { }
void ExecuteTableHolderUpdate::createExecutorListTable() { }
void ExecuteTableHolderUpdate::tryRegisterUser(IUseExecutor*, const char*) { }
void ExecuteTableHolderUpdate::tryRegisterFunctor(const FunctorBase&, const char*) { }

void ExecuteTableHolderDraw::init(const char*, const ExecuteOrder*, int) { }
void ExecuteTableHolderDraw::createExecutorListTable() { }
void ExecuteTableHolderDraw::tryRegisterUser(IUseExecutor*, const char*) { }
void ExecuteTableHolderDraw::tryRegisterFunctor(const FunctorBase&, const char*) { }

ExecuteRequestKeeper::ExecuteRequestKeeper(unsigned long) { }
void ExecuteRequestKeeper::request(LiveActor*, int) { }

void SensorHitGroup::remove(HitSensor*) { }

void EffectKeeper::deleteAndClearEffectAll() { }
void EffectKeeper::update() { }

void ActorActionKeeper::tryStartActionNoAnim(const char*) { }

void Collider::onInvalidate() { }

void HitSensor::update() { }

void ClippingActorHolder::invalidateClipping(LiveActor*) { }
void ClippingActorHolder::validateClipping(LiveActor*) { }
void ClippingDirector::endInit() { }
void CollisionDirector::endInit() { }
void EffectSystem::startScene() { }
void FogDirector::endInit() { }
void ModelKeeper::hide() { }

} // namespace al

namespace nn {
namespace math {
namespace ARMv6 {

void VEC3MulAsm(VEC3*, const VEC3*, float) { }

} // namespace ARMv6
} // namespace math
} // namespace nn

namespace nn {
namespace fs {
void ForceDisableLatencyEmulation() { }
} // namespace fs
} // namespace nn

namespace al {
void initMapPartsActor(LiveActor*, const ActorInitInfo&) { }
bool listenStageSwitchOnAppear(IUseStageSwitch*, const FunctorBase&, const FunctorBase&) { return false; }
void trySyncStageSwitchAppear(LiveActor*) { }
void trySyncStageSwitchKill(LiveActor*) { }
void startHitReaction(const LiveActor*, const char*) { }
bool tryGetArg0(int*, const PlacementInfo&) { return false; }

} // namespace al

// --- Additional stubs for al namespace ---

namespace al {

SensorHitGroup::SensorHitGroup(int, const char*) { }

const sead::Matrix34f* getJointMtxPtr(ModelKeeper*, const char*) { return nullptr; }

bool isExistArchive(const sead::SafeStringBase<char>&) { return false; }

void initActorEffectKeeper(LiveActor*, const ActorInitInfo&, const char*) { }

void makeMtxSRT(sead::Matrix34f*, const LiveActor*) { }

void emitEffect(IUseEffectKeeper*, const char*, const sead::Vector3f*) { }

bool tryEmitEffect(IUseEffectKeeper*, const char*) { return false; }

bool tryStartSe(IUseAudioKeeper*, const sead::SafeStringBase<char>&, int) { return false; }

void StageResourceKeeper::initAndLoadResource(const char*, int, sead::Heap*) { }

CreateFuncPtr<LiveActor>::Type ActorFactory::getCreator(const char*) const { return nullptr; }

void ActorInitInfo::initNew(const ByamlIter*, const ActorInitInfo&) { }

} // namespace al

namespace alByamlLocalUtil {
bool verifiByaml(const u8*) { return false; }
}

namespace al {
bool isInStack(const void*) { return false; }
}

namespace nn {
namespace svc {
void ExitProcess() { }
} // namespace svc
} // namespace nn

// --- Additional stubs for sead symbols ---

namespace sead {

template<> Matrix34<f32>::Matrix34(const Matrix34<f32>&) { }

// ExpHeap::create
ExpHeap* ExpHeap::create(unsigned long, const SafeStringBase<char>&, Heap*, Heap::HeapDirection, bool) { return nullptr; }

// ControllerMgr::sInstance
ControllerMgr* ControllerMgr::sInstance = nullptr;

} // namespace sead

namespace rp {
void requestHitReactionToAttacker(unsigned int, const al::HitSensor*, const al::HitSensor*) { }
}

// --- C entry point ---

int main() { return 0; }
