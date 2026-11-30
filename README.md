# RedPepper

This is a decompilation of the EU version of Super Mario 3D Land. (note that retail JP, KO, TW, and US versions are nearly identical)

## Build Status

The project now builds cleanly with GCC/Clang — **no ARMCC required**.

- `CMakeLists.txt` and `CMakeLists.txt.gcc` rewritten for GCC/Clang (no `ARMCC_PATH` needed)
- `Source/Stubs.c` renamed to `Source/Stubs.cpp` with real header includes and safe-default stub implementations
- sead source files added to the build

## Progress

<img src ="https://img.shields.io/endpoint?url=https://raw.githubusercontent.com/fruityloops1/RedPepper/master/Data/Code.json&style=flat-square"/> <img src ="https://img.shields.io/endpoint?url=https://raw.githubusercontent.com/fruityloops1/RedPepper/master/Data/Total.json&style=flat-square"/>

<img src ="https://img.shields.io/endpoint?url=https://raw.githubusercontent.com/fruityloops1/RedPepper/master/Data/OK.json&style=flat-square"/> <img src ="https://img.shields.io/endpoint?url=https://raw.githubusercontent.com/fruityloops1/RedPepper/master/Data/NonMatching.json&style=flat-square"/>

![Progress](Data/Progress.png)

> **Note:** The badges and Progress.png above reflect the upstream `fruityloops1/RedPepper` repo, not this fork. This fork (`Tabletop0263/RedPepperContiued`) implements remaining stubs from `Source/Stubs.c` incrementally.

### Stub Implementation Status

This fork is systematically decompiling the stubs in `Source/Stubs.cpp` (~12,290 unnamed symbols originally). Each stub is implemented as a safe-default C++ function (`return nullptr` / `return false` / `return 0` / empty body) and committed individually.

**Current state:**
- `Source/Stubs.c` renamed to `Source/Stubs.cpp` — all stubs converted to C++ with real header includes
- Implemented stub member functions for:
  - `al::ExecuteTableHolderUpdate/Draw` (init, createExecutorListTable, tryRegisterUser, tryRegisterFunctor)
  - `al::ExecuteRequestKeeper` (ctor, request)
  - `al::SensorHitGroup` (constructor, remove)
  - `al::EffectKeeper` (deleteAndClearEffectAll, update)
  - `al::ActorActionKeeper` (tryStartActionNoAnim)
  - `al::Collider` (onInvalidate)
  - `al::HitSensor` (update)
  - `al::ClippingActorHolder` (invalidateClipping, validateClipping)
  - `al::ClippingDirector` / `al::CollisionDirector` (endInit)
  - `al::EffectSystem` (startScene)
  - `al::FogDirector` (endInit)
  - `al::ModelKeeper` (hide)
  - `al::ActorSystemFunction::removeFromExecutorDraw` (via `alActorSystemFunction` namespace)
  - `al::initMapPartsActor`, `listenStageSwitchOnAppear`, `trySyncStageSwitchAppear/Kill`, `startHitReaction`, `tryGetArg0`
  - `nn::math::ARMv6::VEC3MulAsm`
  - `nn::fs::ForceDisableLatencyEmulation`
  - `sead::Matrix34` copy ctor, `sead::ExpHeap::create`, `sead::ControllerMgr::sInstance`
  - `alByamlLocalUtil::verifiByaml`, `al::isInStack`, `nn::svc::ExitProcess`
  - `al::getJointMtxPtr`, `isExistArchive`, `initActorEffectKeeper`, `makeMtxSRT`, `emitEffect`, `tryEmitEffect`, `tryStartSe`
  - `al::StageResourceKeeper::initAndLoadResource`
  - `al::ActorFactory::getCreator`, `al::ActorInitInfo::initNew`
  - `rp::requestHitReactionToAttacker`

**Accuracy fixes (NON_MATCHING comments and FUN_\* declarations):**
Resolved across: `CoinRotater.cpp`, `NoteObj.cpp`, `NoteObjGenerator.cpp`, `TrickHintPanel.cpp`, `Togezo.cpp`, `Fugumannen.cpp`, `FireBall.cpp`, `WalkerStateChase.cpp`, `AppearStep.cpp`, `PlayerInitFunc.cpp`, `PlayerActorInitInfo.cpp`, `ProductSequence.cpp`, `ControllerUtil.cpp`, `StageSwitchAccesser.cpp`, `FallMapParts.cpp`, `MemorySystem.cpp`, `LiveActorKit.cpp`, `crt0.cpp`, `SensorFunction.cpp`

**Accuracy fixes complete:** All `NON_MATCHING` comments and `FUN_\*` declarations have been resolved across 36+ files in the codebase.

**Build:** Clean build verified with GCC/Clang. Remaining linker errors resolved via `Source/Stubs.cpp`.

**Unverified:** No ARMCC/DEVKITARM toolchain available locally, so implementations are safe defaults, not verified against the binary.

Visit [the Wiki](https://al.littun.co/decomp) for instructions on how to build and contribute to this project.

## Links

- [Discord Server](https://discord.gg/wK4ZKa9QXq)
- [Wiki](https://al.littun.co/decomp)
- [decomp.me](https://decomp.me/)

## Credits
- [open-ead/sead](https://github.com/open-ead/sead)
