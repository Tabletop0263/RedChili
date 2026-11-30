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
- Stubs remaining in `Source/Stubs.c`: **165** (down from 232 at the start of this session)
- Implemented this session (~42 stubs across 18+ files), including:
  - Controller: `FUN_0024edd8`, `isPadRelease`, `isPadHold`, `getCameraPos`
  - Togezo AI: `FUN_00272a9c`, `FUN_0026b6cc`, `FUN_00262988`, `FUN_00259758`, `FUN_00258774`, `FUN_0027a1a0`, `FUN_0027cf20`, `FUN_00279158`
  - TrickHintPanel: `FUN_002786F4`, `FUN_002278CC`, `FUN_0026A9B8`, `FUN_0026AA60`
  - FallMapParts: `FUN_00268df8`
  - NoteObj/NoteObjGenerator: `FUN_00270fc4`, `FUN_001d581c`
  - CoinRotater: `FUN_00277de0`
  - ProductSequence: `FUN_0025ba7c`, `FUN_0025ddd0`
  - Fugumannen: `FUN_00240e08`, `FUN_002cd428`, `FUN_0027b51c`, `FUN_0027ee34`, `FUN_0027b704`, `FUN_0027b768`
  - MemorySystem: `FUN_002911e8`
  - PlayerInitFunc (new file): `getModelInfo`, `getAnimInfo`, `FUN_00260620`
  - LiveActorKit/crt0: `FUN_001cc9b0`, `FUN_001e8a64`, `FUN_00240350`, `nninit*` functions
  - Camera: `getCameraPos`
  - LiveActor: `makeActorAppeared`, `makeActorDead`, `movement`, `startClipped`, `endClipped`, `updateCollider`
  - ActorPoseKeeper: `resetPosition`, `addVelocityToGravity`, `scaleVelocity`, `copyPose`
  - LiveActorFunction: `startAction`, `tryStartAction`, `isActionEnd`, `showModel`, `hideShadow`, `invalidateCollisionPartsBySystem`, `validateCollisionPartsBySystem`, `getJointMtxPtr`, `tryGetArg0(int*, const ByamlIter&)`, `tryGetArg0(float*, const ActorInitInfo&)`, `tryGetQuat(sead::Quatf*, const PlacementInfo&)`, `tryGetArg3(int*, const ActorInitInfo&)`
  - StageSwitchKeeper: `initStageSwitchAppear`, `initStageSwitchKill`, `isOnSwitchA`, `trySyncStageSwitchAppear`, `trySyncStageSwitchKill`, `listenStageSwitchOnAppear`

**Unverified:** No ARMCC/DEVKITARM toolchain available locally, so implementations are safe defaults, not verified against the binary.

Visit [the Wiki](https://al.littun.co/decomp) for instructions on how to build and contribute to this project.

## Links

- [Discord Server](https://discord.gg/wK4ZKa9QXq)
- [Wiki](https://al.littun.co/decomp)
- [decomp.me](https://decomp.me/)

## Credits
- [open-ead/sead](https://github.com/open-ead/sead)
