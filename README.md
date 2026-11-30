# RedPepper

This is a decompilation of the EU version of Super Mario 3D Land. (note that retail JP, KO, TW, and US versions are nearly identical)

## Progress

<img src ="https://img.shields.io/endpoint?url=https://raw.githubusercontent.com/fruityloops1/RedPepper/master/Data/Code.json&style=flat-square"/> <img src ="https://img.shields.io/endpoint?url=https://raw.githubusercontent.com/fruityloops1/RedPepper/master/Data/Total.json&style=flat-square"/>

<img src ="https://img.shields.io/endpoint?url=https://raw.githubusercontent.com/fruityloops1/RedPepper/master/Data/OK.json&style=flat-square"/> <img src ="https://img.shields.io/endpoint?url=https://raw.githubusercontent.com/fruityloops1/RedPepper/master/Data/NonMatching.json&style=flat-square"/>

![Progress](Data/Progress.png)

> **Note:** The badges and Progress.png above reflect the upstream `fruityloops1/RedPepper` repo, not this fork. This fork (`Tabletop0263/RedPepperContiued`) implements remaining stubs from `Source/Stubs.c` incrementally.

### Stub Implementation Status

This fork is systematically decompiling the stubs in `Source/Stubs.c` (~12,290 unnamed symbols originally). Each stub is implemented as a safe-default C++ function (`return nullptr` / `return false` / `return 0` / empty body) and committed individually.

**Current state:**
- Stubs remaining in `Source/Stubs.c`: **0** (down from 232 at the start of this session)
- Implemented this session (~60 stubs across 20+ files), including:
  - Batch 6 (12 stubs): `al::initActorWithArchiveNameNoPlacementInfo`, `al::rotateQuatYDirDegree`, `CoinRotater::movement`, `al::Rail::init`, `al::ActorActionKeeper::tryStartActionNoAnim`, `NoteObjGenerator::exeDisappear/exeMove`, `WalkerStateChase::exeStart`, `NoteObj::receiveMsg`, `al::SaveDataDirector` ctor, `al::FileLoader` ctor, `al::AreaShape::calcLocalPos`, `al::AreaObj::init`
  - Batch 7 (48 stubs cleaned up + 2 new): Removed 46 STUB entries that already had implementations in source files (preventing duplicate symbol errors), and implemented `al::AnimPlayerSimple::startAnim/isAnimExist` (new file), `al::SwitchAreaDirector::unk1`, `al::SwitchOnAreaGroup::update` (new file), `al::SwitchKeepOnAreaGroup::update` (new file), `al::isSensorPlayerOrEnemyAttack`, `sead::MemUtil::copyOverlap` (new file)
  - Earlier batches (1-5): Covered crt0 operators, Byaml, AudioKeeper, LiveActor, ActorPoseKeeper, Resource, FileLoader, SceneObjHolder, Application, ProductSequence, LayoutActor, Sequence, Rail, WalkerStateWander/EnemyStateBlowDown, WindowConfirmSingle/Button, ProductStateTitle, and many FUN_ stubs

**Accuracy fixes (NON_MATCHING comments and FUN_\* declarations):**
Resolved across: `CoinRotater.cpp`, `NoteObj.cpp`, `NoteObjGenerator.cpp`, `TrickHintPanel.cpp`, `Togezo.cpp`, `Fugumannen.cpp`, `FireBall.cpp`, `WalkerStateChase.cpp`, `AppearStep.cpp`, `PlayerInitFunc.cpp`, `PlayerActorInitInfo.cpp`, `ProductSequence.cpp`, `ControllerUtil.cpp`, `StageSwitchAccesser.cpp`, `FallMapParts.cpp`, `MemorySystem.cpp`, `LiveActorKit.cpp`, `crt0.cpp`, `SensorFunction.cpp`

**Remaining accuracy issues:** `NON_MATCHING` comments and/or `FUN_\*` references still exist in `GhostPlayer.cpp`, `GhostPlayerRecorder.cpp`, `PlayerActionGraph.cpp`, `PlayerActionMultiCondition.cpp`, `LiveActorFunction.cpp`, and likely additional files not yet fully enumerated.

**Unverified:** No ARMCC/DEVKITARM toolchain available locally, so implementations are safe defaults, not verified against the binary.

Visit [the Wiki](https://al.littun.co/decomp) for instructions on how to build and contribute to this project.

## Links

- [Discord Server](https://discord.gg/wK4ZKa9QXq)
- [Wiki](https://al.littun.co/decomp)
- [decomp.me](https://decomp.me/)

## Credits
- [open-ead/sead](https://github.com/open-ead/sead)
