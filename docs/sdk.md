# The Nintendo SDK in MM3D's code

What of the image is Nintendo's 3DS SDK (the `nn::` libraries) rather than the game, and whether
zeldaret/oot3d's SDK sources help. Addresses are USA 1.1. Read from the image and compiled with
the project's compilers; nothing here was run in the game.

## zeldaret/oot3d's `library/3ds_sdk`

OoT3D's project has a `library/3ds_sdk` directory, but it is almost all declarations: of its 23
source files, 21 only include a header. Two hold code:

- `src/nn/err/err.cpp`: `nn::err::CTR::FatalErr::Throw`, `ThrowFatalErr`, a static initialiser
  and three one-line getters;
- `src/nn/svc/svc.cpp`: two inline-assembly system-call stubs (`svc 0x23`, `svc 0x32`).

Every file was compiled with OoT3D's SDK flags (`library/CMakeLists.txt`, less the Japanese-locale
options) by each armcc build in the community archive, 14 in all, and compared with every MM3D
function (`tools/near_match.py`'s method).

| OoT3D function | MM3D | Result |
|---|---|---|
| `FatalErr::Throw` | `0x0012dd38` (56 bytes) | 13 of 14 words identical with RVCT 4.1 b713 to b1454. The 14th is a call to `svc::SendSyncRequest` in OoT3D's object and the `svc 0x32` itself, inlined, in MM3D. |
| `ThrowFatalErr` | `0x00192e1c` (48 bytes), by role | No match: MM3D's takes one more argument and has the SDK revision constant `0xD798` where OoT3D's has `0x8C2F`, a newer SDK. |
| static initialiser | none confirmed | A generic shape; the best candidates score 0.91. |
| the getters | none | 12- and 16-byte `ldr`/`bx lr` shapes that match dozens of functions: no evidence. |

`svc.cpp` does not compile under wibo (the compiler's error path calls a Windows function wibo
lacks), so its two stubs were not compared. Six standalone `svc N; bx lr` functions exist in MM3D
(`0x00103ecc`, `0x0010fe28`, `0x0012a174`, `0x0012a198`, `0x0014c210`, `0x001bee44`); most system
calls are inlined.

**What this means:**

- **The SDK was built with another compiler.** `FatalErr::Throw` agrees with RVCT 4.1 (build 713 or
  later) and not with 5.04 build 82, which builds the game ([`compiler.md`](./compiler.md)). Nintendo
  shipped the SDK as prebuilt libraries, so this is expected. "The compiler", below, has the evidence
  from MM3D's own code and how SDK files are built.
- **No free progress.** No OoT3D SDK function compiles to an MM3D function exactly, and there are
  too few of them to matter.

## The compiler

RVCT 4.1, with the game's flags and `--fpu=softvfp`. 30 small SDK functions were written in C from their own code and compiled with
all 15 armcc builds the project has:

| Build | Match |
|---|---|
| 4.1 b713, b791, b844, b894, b921, b1049, b1440, b1454 | 26 of 30 |
| 5.04 b27, b82 | 17 of 30 |
| 4.0 (four builds), 4.1 b561 | 15 of 30 |

- **Nothing in the sample needs another build.** The four that 4.1 misses match with none.
- **The mark of 4.1** is a result tested with `and r1, r0, #0x80000000` / `cmp r1, #0`. 4.1 gives it for
  `(value & 0x80000000) != 0`. 5.04 gives it only when the masked value is compared as signed, and then the request
  functions still differ. 107 functions in the image have it, and none of them has matched with 5.04.
- **The build number.** The eight 4.1 builds in the first row give the same code for the sample, so it cannot tell
  them apart. The project uses b1049.
- **Flags.** `-O3 -Otime`, as the game: `-O2` or `-Ospace` match fewer. `--fpu=softvfp`, which the game's files do not
  have, changes which registers functions without any floating point use. `FUN_005d0b24` (216 bytes) is 8 words off
  without it and matches with it, and `cfguInit` goes from 14 words off to 6 (its return type, below, gives the
  rest). `--fpu=softvfp+vfpv2`, `--fpu=vfpv2` and leaving out `--fpmode=fast` do not have this effect.
- **Results are returned as the class.** A function returning `SdkResult` rather than `s32`, and calling functions that
  do, compiles differently: `FUN_0012fefc`, `FUN_005d07fc` and `cfguInit` match only that way.

`compile.py` builds the files in `src/sdk/` with 4.1 b1049 and `--fpu=softvfp`, and everything else with 5.04 b82
(`armcc_for`, `cflags_for`). An SDK
function that also matches with 5.04 can stay where it is. SDK inline functions compiled into the game's own files were
built with 5.04, so those files stay in `src/game/`.

`include/sdk/result.h` has the result class for these files. 4.1 compiles the failure test differently at
different depths of inline functions, so it has two: `IsFailure()` for a request that returns its result, and
`SdkResult_Failed()` for a caller that reports the failure (`lsrs r1, r0, #31`).

### The sound library's setting

The sound library's player and command code was built with RVCT 4.1 as well, but with the game's flags alone: hardware
floats, no `--fpu=softvfp`. Of the first 79 of its functions written in C:

| Matches with | Functions |
|---|---|
| all three settings | 40 |
| 4.1 with hardware floats only | 26 |
| 4.1, with or without `--fpu=softvfp` | 8 |
| hardware floats, 4.1 or 5.04 | 5 |

None matches with one of the other two settings and not with this one. The 26 include functions without any floating
point use, such as `0x5D3DC0` and `0x166718`.

- **What it covers:** the players (`0x193F34` and the classes derived from it), the command lists they fill for the
  sound thread (`0x17D1BC`, `0x166600`), and the tracks, voices and stream loaders those commands drive. Most of it is
  at `0x5D0F08`-`0x5DB1F8` and `0x60B680`-`0x60ED88`.
- **What it does not cover:** the SDK, and the sound archive's reader. `0x60CDBC` matches with `--fpu=softvfp` only.
- **Struct copies:** 4.1 with hardware floats copies a struct of four words or more with `vldmia`/`vstmia`, as
  `0x60CCC8` does.

`compile.py` builds the files in `src/sound/` this way. A function that matches with this setting is not the sound
library's for that alone: it goes there when its callers, its data or its neighbours show what it is.

## How much of the image is SDK

The SDK is linked in among the game's own objects, not as one block, and the image holds no
`nn::` strings or mangled `nn` names to find it by. `tools/progress_categories.py` finds it from
markers and the call graph; its counts, all code bytes (without literal pools):

```bash
python3 tools/progress_categories.py --stats
```

| Set | Functions | Code bytes |
|---|---|---|
| contain an `svc` or read the TLS register (`mrc p15, 0, rX, c13, c0, 3`) | 262 | 59,256 |
| of them, the game's own (below) | 70 | 39,076 |
| of them, only system calls the SDK's inline wrappers make | 48 | 11,352 |
| of them, a strong marker | 144 | 8,828 |
| named or known as the SDK's | 202 | 19,740 |
| **seeds** (strong markers and named) | **220** | **20,960** |
| **`sdk` category** (the seeds and the closure) | **227** | **22,396** |

**The marker alone is not proof.** The first version of this page counted all 262 as SDK. But
the SDK's header-inline wrappers compile system calls into the game's own code: `Game_Loop` and
`Play_Main` sleep with `svc 0x0A` (SleepThread), `Actor_UpdateAll` reads the tick with
`svc 0x28` (GetSystemTick). So:

- **The game's own** functions are never SDK: those a location string anchors to a game source
  file, those the project names (except the SDK's names, below), and every function whose code
  reaches one of them (calls, branches to, takes the address of), transitively, since the SDK
  does not call the game. 70 of the 262 are such.
- **Inline system calls** (SleepThread 0x0A, ReleaseMutex 0x14, SignalEvent 0x18, ClearEvent
  0x19, CloseHandle 0x23, WaitSynchronization1 0x24, GetSystemTick 0x28) do not make a seed. 64
  of the 70 use these and no others.
- **Strong markers** do: any other system call, or the TLS read (an IPC request, `svc 0x32`,
  builds its command in the thread-local buffer; 122 functions have both).
- **Named** SDK functions are seeds whoever calls them: an `nn` C name (`nngxRunCmdlist`), a
  method of its gyroscope or touch panel reader (`GyroscopeReader_*`, and five methods with no confirmed name;
  [`motion.md`](./motion.md), [`ui.md`](./ui.md)), a mangled `nn::` name,
  one of libctru's names (below), or a function that loads a string naming `nn::` (none in USA 1.1). So are the five
  functions of its stereo camera code, which have no confirmed name ("Purpose known, name not known").

From the seeds, the closure ([`runtime_library.md`](./runtime_library.md), "How each function is
classified") adds the functions only SDK or runtime code reaches: 7, among them the HID ring
buffer readers (`0x1306DC` takes up to 32 gyroscope samples, `0x130568` up to 7 touch samples)
and the gyroscope's calibration code.

Spot check of 10 added functions, picked at random (seed 5) and read in the disassembly:

| Function | Reached from | What it does | SDK? |
|---|---|---|---|
| `0x108A54` | an IPC seed | calls two optional callbacks from a global table | plausible |
| `0x11469C` | `GyroscopeReader_Reset` | guarded one-time setup of the reader's default parameters | yes |
| `0x122780` | `0x11469C` only | copies the 0x48-byte parameter block | yes |
| `0x12A0F4` | an SDK seed | virtual call with the return address set to an `svc` stub | yes |
| `0x12E958` | `GyroscopeReader_ReadLocal` | reads the raw samples through the reader's objects | yes |
| `0x12EA1C` | `GyroscopeReader_ReadLocal` | scales 16-bit samples to floats | yes |
| `0x130568` | `FUN_00122650`, the touch panel reader's | reads up to 7 entries of a shared-memory ring | yes |
| `0x1306DC` | `GyroscopeReader_ReadLocal` | the same for up to 32 entries | yes |
| `0x13C578` | an SDK seed | takes a lock without waiting (`ldrex`/`strex`): negates a positive lock word | yes |
| `0x13CF28` | `0x12E958` only | subtracts the calibration offsets from a 3-axis sample | yes |

An earlier version of the closure failed this check, and the rules above are what fixed it:
seeded with every `svc`, it reached `Game_Loop` and the whole game; with only the anchored and
named game functions as a barrier, it still added game code behind functions with an inlined
`CloseHandle`, and behind ARM rows that hold two functions (an IPC wrapper at `0x1D9684` whose
row runs on into the code after it). A reference from such a row no longer counts.

## Service commands and system calls

The SDK reaches the system by system calls and by commands to its services. A command is a header word written to
the thread's command buffer (`mrc p15, 0, rX, c13, c0, 3`, +0x80) and sent with `svc 0x32` on the service's handle;
the header holds the command's number and its parameter counts. The names below are
[libctru](https://github.com/devkitPro/libctru)'s, which documents the same services openly (read at `b6a1487`).
Commands libctru has no function for are named from the Azahar emulator ("Names from Azahar", below).
Neither gives the SDK's own names. Read from the image, not run.

A function has a full name when all three hold:

- the header word, system call number or GPU command number is in its code, or in the one function it wraps;
- the handle is known to be the service's: the code opens it by the service's name;
- libctru, or Azahar where libctru has no function, has that number with the same parameter counts under that service.

A function that sends no command has a full name only when its code matches one zeldaret/oot3d names ("Names from
OoT3D's code", below).

One command can have several functions. The one that sends it has libctru's name, and a wrapper adds a suffix of
this project's: `_Locked` (holds the APT lock), `_WithSession` (fills in the session handle), `_CheckResult` (tests
the result), `_ByValue` (returns the answer), `_ToEvent` (stores the handle in an event object) and `_BuiltIn` (passes the
program image the executable holds). The candidates use three more: `_Thunk` (only a branch), `_AptEvent` (on APT's
parameter event) and `_Member` (on an event inside its argument).

How each handle is known:

| Service | Handle | Opened by |
|---|---|---|
| APT | `0x6A454C` | `0x11545C`, with the name at `0x6A4534` (`APT:A`) |
| `cfg:u` | `0x6A455C` | `0x1219DC` |
| `dsp::DSP` | `0x6A3EB8` | `0x13C860` |
| `fs:USER` | `0x6A3EDC` | `0x107D7C` |
| `gsp::Gpu` | `0x6B082C` | `0x12F430`; `0x154264` returns its address |
| `hid:USER` | `0x6B0838` | `0x108328`, with the name at `0x62BCAC` |
| `ir:USER` | `0x6B09B0` | `0x1D536C` |
| `ndm:u` | `0x6B09B4` | `0x114B88` |
| `ptm:u` | `0x6B08A8` | `0x162568` |
| `srv:` | `0x6B08C8` | `0x15209C`, a port |
| `y2r:u` | `0x6A4080` | `0x13D454` |

The `fs file` commands go to the handle an open file holds (`0x60AF8C` returns it).

### Named functions

| Address | Name | Service | Command | Traced through |
|---|---|---|---|---|
| `0x1066C0` | `svcControlMemory` | system call | `svc 0x01` | only this system call |
| `0x1066E4` | `svcGetResourceLimit` | system call | `svc 0x38` | only this system call |
| `0x108910` | `srvRegisterClient` | `srv:` | `0x00010002` | sends it |
| `0x108C00` | `APT_CloseApplication` | APT | `0x00270044` | sends it |
| `0x108C54` | `APT_PrepareToCloseApplication` | APT | `0x00220040` | sends it |
| `0x10FDC8` | `svcCreateAddressArbiter` | system call | `svc 0x21` | only this system call |
| `0x10FDE0` | `svcGetThreadId` | system call | `svc 0x37` | only this system call |
| `0x10FDF8` | `svcQueryMemory` | system call | `svc 0x02` | only this system call |
| `0x10FE28` | `svcSleepThread` | system call | `svc 0x0a` | only this system call; the linker put it at the calls |
| `0x113174` | `FSUSER_InitializeWithSdkVersion_WithSession` | `fs:USER` | `0x08610042` | `0x121248`, with the fs session and SDK version filled in |
| `0x1131A0` | `FSUSER_SetPriority` | `fs:USER` | `0x08620040` | sends it |
| `0x114A78` | `HIDUSER_GetHandles` | `hid:USER` | `0x000a0000` | sends it |
| `0x114AF0` | `HIDUSER_EnableGyroscope` | `hid:USER` | `0x00130000` | sends it |
| `0x114B88` | `ndmuInit` | `ndm:u` | `0x00050100` | opens `ndm:u` once through `0x16356C` |
| `0x114D10` | `srvEnableNotification` | `srv:` | `0x00020000` | sends it |
| `0x115374` | `APT_Initialize` | APT | `0x00020080` | sends it |
| `0x1153C4` | `APT_GetLockHandle` | APT | `0x00010040` | sends it |
| `0x11D868` | `svcConnectToPort` | system call | `svc 0x2d` | only this system call |
| `0x11D880` | `svcCreateThread` | system call | `svc 0x08` | only this system call |
| `0x11D8A4` | `svcDuplicateHandle` | system call | `svc 0x27` | only this system call |
| `0x1211F0` | `FSUSER_FormatSaveData` | `fs:USER` | `0x084c0242` | sends it |
| `0x121248` | `FSUSER_InitializeWithSdkVersion` | `fs:USER` | `0x08610042` | sends it |
| `0x1219B4` | `cfguInit_CheckResult` | `cfg:u` | `0x00050100` | `0x1219DC`, then tests the result |
| `0x1219DC` | `cfguInit` | `cfg:u` | `0x00050100` | opens `cfg:u` through `0x16356C`; counts its users |
| `0x121B8C` | `cfguExit` | `cfg:u` | `svc 0x23` | drops a user; the last one closes the handle |
| `0x122A84` | `HIDUSER_EnableAccelerometer` | `hid:USER` | `0x00110000` | sends it |
| `0x122B10` | `HIDUSER_GetGyroscopeRawToDpsCoefficient` | `hid:USER` | `0x00150000` | sends it |
| `0x122B50` | `NDMU_SuspendDaemons` | `ndm:u` | `0x00060040` | sends it |
| `0x122BC4` | `srvReceiveNotification` | `srv:` | `0x000b0000` | sends it |
| `0x12A11C` | `svcArbitrateAddressNoTimeout` | system call | `svc 0x22` | only this system call |
| `0x12A17C` | `svcGetProcessId` | system call | `svc 0x35` | only this system call |
| `0x12A194` | `svcGetSystemTick` | system call | `svc 0x28` | only this system call |
| `0x12D8A8` | `FSUSER_OpenArchive` | `fs:USER` | `0x080c00c2` | sends it |
| `0x12D908` | `FSUSER_CloseArchive` | `fs:USER` | `0x080e0080` | sends it |
| `0x12D938` | `FSUSER_OpenFileDirectly` | `fs:USER` | `0x08030204` | sends it |
| `0x12DC84` | `CFGU_GetConfigInfoBlk2` | `cfg:u` | `0x00010082` | sends it |
| `0x12EC2C` | `srvGetServiceHandleDirect` | `srv:` | `0x00050100` | sends it |
| `0x12EC88` | `Y2RU_DriverFinalize` | `y2r:u` | `0x002c0000` | sends it |
| `0x12ECB8` | `Y2RU_DriverInitialize` | `y2r:u` | `0x002b0000` | sends it |
| `0x12F538` | `GSPGPU_WriteHWRegs_WithSession` | `gsp::Gpu` | `0x00010082` | `0x13F234`, with the gsp session filled in |
| `0x12F5C8` | `GSPGPU_FlushDataCache_WithSession` | `gsp::Gpu` | `0x00080082` | `0x13F2E8`, with the gsp session filled in |
| `0x12F6FC` | `GSPGPU_WriteHWRegsWithMask_WithSession` | `gsp::Gpu` | `0x00020084` | `0x13F324`, with the gsp session filled in |
| `0x12FB24` | `APT_CancelParameter_Locked` | APT | `0x000f0100` | `0x13FA38`, holding the APT lock (`0x13F6F4`, `0x13F74C`) |
| `0x12FB78` | `APT_GetAppletManInfo_Locked` | APT | `0x00050040` | `0x13FB64`, holding the APT lock (`0x13F6F4`, `0x13F74C`) |
| `0x13024C` | `APT_ReplySleepNotificationComplete_Locked` | APT | `0x003f0040` | `0x13FC8C`, holding the APT lock (`0x13F6F4`, `0x13F74C`) |
| `0x130270` | `APT_SleepSystem` | APT | `0x00420080` | sends it |
| `0x1302A8` | `APT_InquireNotification` | APT | `0x000b0040` | sends it |
| `0x1302EC` | `APT_Enable` | APT | `0x00030040` | sends it |
| `0x130324` | `APT_GlanceParameter_Locked` | APT | `0x000e0080` | `0x13FA94`, holding the APT lock (`0x13F6F4`, `0x13F74C`) |
| `0x13C100` | `FSUSER_GetPriority_WithSession` | `fs:USER` | `0x08630000` | `0x1515F4`, with the fs session filled in |
| `0x13C784` | `CFGU_GetSystemLanguage` | `cfg:u` | `0x00010082` | `0x12DC84`, one byte of config block 0xA0002 |
| `0x13C92C` | `DSP_LoadComponent_BuiltIn` | `dsp::DSP` | `0x001100c2` | `0x151C24`, with the program image at `0x6A4590` (0xC288 bytes) |
| `0x13D418` | `y2rExit` | `y2r:u` | `0x002c0000` | `0x12EC88`, then closes the handle |
| `0x13D454` | `y2rInit` | `y2r:u` | `0x002b0000` | opens the service, then `0x12ECB8`; closes it if that fails |
| `0x13ECEC` | `GX_RequestDma` | `gsp::Gpu` | `GX command 0` | through `0x153F18` |
| `0x13ED6C` | `GX_MemoryFill` | `gsp::Gpu` | `GX command 2` | through `0x153F18` |
| `0x13EDDC` | `GX_ProcessCommandList` | `gsp::Gpu` | `GX command 1` | through `0x153F18`, after a cache flush (GX command 5) |
| `0x13EEAC` | `GX_TextureCopy` | `gsp::Gpu` | `GX command 4` | through `0x153F18` |
| `0x13F164` | `GSPGPU_RestoreVramSysArea_WithSession` | `gsp::Gpu` | `0x001a0000` | `0x1541CC`, with the gsp session filled in |
| `0x13F18C` | `GX_DisplayTransfer` | `gsp::Gpu` | `GX command 3` | through `0x153F18` |
| `0x13F234` | `GSPGPU_WriteHWRegs` | `gsp::Gpu` | `0x00010082` | sends it |
| `0x13F27C` | `GSPGPU_AcquireRight` | `gsp::Gpu` | `0x00160042` | sends it |
| `0x13F2C0` | `GSPGPU_ReleaseRight` | `gsp::Gpu` | `0x00170000` | sends it |
| `0x13F2E8` | `GSPGPU_FlushDataCache` | `gsp::Gpu` | `0x00080082` | sends it |
| `0x13F324` | `GSPGPU_WriteHWRegsWithMask` | `gsp::Gpu` | `0x00020084` | sends it |
| `0x13F59C` | `APT_AppletUtility_Locked` | APT | `0x004b00c2` | `0x154A18`, holding the APT lock (`0x13F6F4`, `0x13F74C`) |
| `0x13F728` | `APT_NotifyToWait_Locked` | APT | `0x00430040` | `0x13F954`, holding the APT lock (`0x13F6F4`, `0x13F74C`) |
| `0x13F85C` | `APT_ReplySleepQuery_Locked` | APT | `0x003e0080` | `0x13FB20`, holding the APT lock (`0x13F6F4`, `0x13F74C`) |
| `0x13F954` | `APT_NotifyToWait` | APT | `0x00430040` | sends it |
| `0x13F98C` | `APT_SendParameter` | APT | `0x000c0104` | sends it |
| `0x13F9E4` | `APT_JumpToHomeMenu` | APT | `0x002c0044` | sends it |
| `0x13FA38` | `APT_CancelParameter` | APT | `0x000f0100` | sends it |
| `0x13FA94` | `APT_GlanceParameter` | APT | `0x000e0080` | sends it |
| `0x13FB20` | `APT_ReplySleepQuery` | APT | `0x003e0080` | sends it |
| `0x13FB64` | `APT_GetAppletManInfo` | APT | `0x00050040` | sends it |
| `0x13FBD4` | `APT_StartSystemApplet` | APT | `0x001f0084` | sends it |
| `0x13FC24` | `APT_PrepareToJumpToHomeMenu` | APT | `0x002b0000` | sends it |
| `0x13FC54` | `APT_PrepareToStartSystemApplet` | APT | `0x00190040` | sends it |
| `0x13FC8C` | `APT_ReplySleepNotificationComplete` | APT | `0x003f0040` | sends it |
| `0x1515F4` | `FSUSER_GetPriority` | `fs:USER` | `0x08630000` | sends it |
| `0x15162C` | `FSUSER_ControlArchive` | `fs:USER` | `0x080d0144` | sends it |
| `0x151BAC` | `CFGU_SecureInfoGetRegion_ByValue` | `cfg:u` | `0x00020000` | `0x1622B0`, returning the region |
| `0x151C24` | `DSP_LoadComponent` | `dsp::DSP` | `0x001100c2` | sends it |
| `0x151C84` | `DSP_UnloadComponent` | `dsp::DSP` | `0x00120000` | sends it |
| `0x15209C` | `srvInit` | `srv:` | `0x00010002` | connects to the port `srv:`, then `0x108910`; counts its users |
| `0x153E90` | `GSPGPU_ReadHWRegs_WithSession` | `gsp::Gpu` | `0x00040080` | `0x164E98`, with the gsp session filled in |
| `0x153F18` | `gspSubmitGxCommand` | `gsp::Gpu` | `0x000c0000` | writes 8 words to the 15-slot command queue, then `0x164F24` for the first |
| `0x154020` | `GSPGPU_SetLcdForceBlack_WithSession` | `gsp::Gpu` | `0x000b0040` | `0x164EEC`, with the gsp session filled in |
| `0x1541A4` | `GSPGPU_SaveVramSysArea` | `gsp::Gpu` | `0x00190000` | sends it |
| `0x1541CC` | `GSPGPU_RestoreVramSysArea` | `gsp::Gpu` | `0x001a0000` | sends it |
| `0x1541F4` | `GSPGPU_RegisterInterruptRelayQueue` | `gsp::Gpu` | `0x00130042` | sends it |
| `0x1547A8` | `APT_SendCaptureBufferInfo_Locked` | APT | `0x00400042` | `0x164F4C`, holding the APT lock (`0x13F6F4`, `0x13F74C`) |
| `0x1549D4` | `APT_IsRegistered` | APT | `0x00090040` | sends it |
| `0x154A18` | `APT_AppletUtility` | APT | `0x004b00c2` | sends it |
| `0x154A94` | `APT_ReceiveParameter` | APT | `0x000d0080` | sends it |
| `0x1622B0` | `CFGU_SecureInfoGetRegion` | `cfg:u` | `0x00020000` | sends it |
| `0x162344` | `DSP_SetSemaphoreMask_WithSession` | `dsp::DSP` | `0x00170040` | `0x17AC0C`, with the dsp session filled in |
| `0x162370` | `DSP_GetSemaphoreHandle_WithSession` | `dsp::DSP` | `0x00160000` | `0x17AC44`, with the dsp session filled in |
| `0x162568` | `ptmuInit` | `ptm:u` | `0x00050100` | opens `ptm:u` once through `0x16356C` |
| `0x162874` | `ptmuExit` | `ptm:u` | `svc 0x23` | closes the handle `0x162568` opened |
| `0x16356C` | `srvGetServiceHandle` | `srv:` | `0x00050100` | `0x12EC2C`, after testing that srv: is open and the name fits |
| `0x16371C` | `Y2RU_StartConversion_CheckResult` | `y2r:u` | `0x00260000` | `0x17B568`, then tests the result |
| `0x163744` | `Y2RU_IsBusyConversion_ByValue` | `y2r:u` | `0x00280000` | `0x17B598`, returning the answer |
| `0x163798` | `Y2RU_GetTransferEndEvent_ToEvent` | `y2r:u` | `0x000f0000` | `0x17B64C`, storing the handle in an event object |
| `0x164E98` | `GSPGPU_ReadHWRegs` | `gsp::Gpu` | `0x00040080` | sends it |
| `0x164EEC` | `GSPGPU_SetLcdForceBlack` | `gsp::Gpu` | `0x000b0040` | sends it |
| `0x164F24` | `GSPGPU_TriggerCmdReqQueue` | `gsp::Gpu` | `0x000c0000` | sends it |
| `0x164F4C` | `APT_SendCaptureBufferInfo` | APT | `0x00400042` | sends it |
| `0x17AA38` | `DSP_SetSemaphore_WithSession` | `dsp::DSP` | `0x00070040` | `0x192C70`, with the dsp session filled in |
| `0x17AA64` | `DSP_RecvDataIsReady_WithSession` | `dsp::DSP` | `0x00020040` | `0x192CA8`, with the dsp session filled in |
| `0x17AA98` | `DSP_WriteProcessPipe_WithSession` | `dsp::DSP` | `0x000d0082` | `0x192CEC`, with the dsp session filled in |
| `0x17AAE0` | `DSP_ReadPipeIfPossible_WithSession` | `dsp::DSP` | `0x001000c0` | `0x192D34`, with the dsp session filled in |
| `0x17AB34` | `DSP_RegisterInterruptEvents_WithSession` | `dsp::DSP` | `0x00150082` | `0x17AC78`, with the dsp session filled in |
| `0x17ABCC` | `DSP_ConvertProcessAddressFromDspDram_WithSession` | `dsp::DSP` | `0x000c0040` | `0x192D9C`, with the dsp session filled in |
| `0x17AC0C` | `DSP_SetSemaphoreMask` | `dsp::DSP` | `0x00170040` | sends it |
| `0x17AC44` | `DSP_GetSemaphoreHandle` | `dsp::DSP` | `0x00160000` | sends it |
| `0x17AC78` | `DSP_RegisterInterruptEvents` | `dsp::DSP` | `0x00150082` | sends it |
| `0x17ACB4` | `DSP_RecvData_WithSession` | `dsp::DSP` | `0x00010040` | `0x192DD8`, with the dsp session filled in |
| `0x17AD80` | `PTMU_GetStepHistory` | `ptm:u` | `0x000b00c2` | sends it |
| `0x17B2D8` | `Y2RU_SetRotation` | `y2r:u` | `0x00050040` | sends it |
| `0x17B314` | `Y2RU_SetSendingU` | `y2r:u` | `0x00110102` | sends it |
| `0x17B370` | `Y2RU_SetSendingV` | `y2r:u` | `0x00120102` | sends it |
| `0x17B3CC` | `Y2RU_SetSendingY` | `y2r:u` | `0x00100102` | sends it |
| `0x17B428` | `Y2RU_SetReceiving` | `y2r:u` | `0x00180102` | sends it |
| `0x17B484` | `Y2RU_SetInputLines` | `y2r:u` | `0x001c0040` | sends it |
| `0x17B4C0` | `Y2RU_SetInputFormat` | `y2r:u` | `0x00010040` | sends it |
| `0x17B4FC` | `Y2RU_StopConversion` | `y2r:u` | `0x00270000` | sends it |
| `0x17B52C` | `Y2RU_SetOutputFormat` | `y2r:u` | `0x00030040` | sends it |
| `0x17B568` | `Y2RU_StartConversion` | `y2r:u` | `0x00260000` | sends it |
| `0x17B598` | `Y2RU_IsBusyConversion` | `y2r:u` | `0x00280000` | sends it |
| `0x17B5D4` | `Y2RU_SetBlockAlignment` | `y2r:u` | `0x00070040` | sends it |
| `0x17B610` | `Y2RU_SetInputLineWidth` | `y2r:u` | `0x001a0040` | sends it |
| `0x17B64C` | `Y2RU_GetTransferEndEvent` | `y2r:u` | `0x000f0000` | sends it |
| `0x17B688` | `Y2RU_SetStandardCoefficient` | `y2r:u` | `0x00200040` | sends it |
| `0x17B6C4` | `Y2RU_SetTransferEndInterrupt` | `y2r:u` | `0x000d0040` | sends it |
| `0x17B700` | `Y2RU_SetAlpha` | `y2r:u` | `0x00220040` | sends it |
| `0x17BB6C` | `GSPGPU_ImportDisplayCaptureInfo` | `gsp::Gpu` | `0x00180000` | sends it |
| `0x182534` | `svcWaitSynchronizationN` | system call | `svc 0x25` | only this system call |
| `0x192C70` | `DSP_SetSemaphore` | `dsp::DSP` | `0x00070040` | sends it |
| `0x192CA8` | `DSP_RecvDataIsReady` | `dsp::DSP` | `0x00020040` | sends it |
| `0x192CEC` | `DSP_WriteProcessPipe` | `dsp::DSP` | `0x000d0082` | sends it |
| `0x192D34` | `DSP_ReadPipeIfPossible` | `dsp::DSP` | `0x001000c0` | sends it |
| `0x192D9C` | `DSP_ConvertProcessAddressFromDspDram` | `dsp::DSP` | `0x000c0040` | sends it |
| `0x192DD8` | `DSP_RecvData` | `dsp::DSP` | `0x00010040` | sends it |
| `0x193954` | `srvPublishToSubscriber` | `srv:` | `0x000c0080` | sends it |
| `0x1B4448` | `DSP_FlushDataCache_WithSession` | `dsp::DSP` | `0x00130082` | `0x1B4484`, with the dsp session filled in |
| `0x1B4484` | `DSP_FlushDataCache` | `dsp::DSP` | `0x00130082` | sends it |
| `0x1BED60` | `svcCreateEvent` | system call | `svc 0x17` | only this system call |
| `0x1D8804` | `svcCreateMemoryBlock` | system call | `svc 0x1e` | only this system call |
| `0x5C6C08` | `FSUSER_DeleteFile` | `fs:USER` | `0x08040142` | sends it |
| `0x5C6C58` | `FSUSER_OpenFile` | `fs:USER` | `0x080201c2` | sends it |
| `0x5C6CCC` | `FSFILE_SetPriority` | fs file | `0x080a0040` | sends it |
| `0x5C6CFC` | `FSFILE_OpenLinkFile` | fs file | `0x080c0000` | sends it |
| `0x5C6D34` | `FSFILE_Read` | fs file | `0x080200c2` | sends it |
| `0x5C6D8C` | `FSFILE_Close` | fs file | `0x08080000` | sends it |
| `0x5C6DB8` | `FSFILE_Write` | fs file | `0x08030102` | sends it |
| `0x5C6E18` | `FSFILE_GetSize` | fs file | `0x08040000` | sends it |
| `0x5C6E50` | `FSFILE_SetSize` | fs file | `0x08050080` | sends it |
| `0x5D03E4` | `APT_IsRegistered_Locked` | APT | `0x00090040` | `0x1549D4`, holding the APT lock (`0x13F6F4`, `0x13F74C`) |
| `0x5D0C10` | `APT_StartLibraryApplet` | APT | `0x001e0084` | sends it |
| `0x5D0C98` | `APT_PrepareToStartLibraryApplet` | APT | `0x00180040` | sends it |

### Candidates

These keep `FUN_<address>`; the name is in the `candidate` column of `symbols/functions.csv`. The first group does
what a libctru function does, step for step, but no command or single system call identifies it.

| Address | Candidate | What agrees |
|---|---|---|
| `0x1081D4` | `__sync_init` | creates the address arbiter the locks and events wait on (`0x6B08A4`, svcCreateAddressArbiter), once |
| `0x108328` | `hidInit` | opens hid:USER, gets its handles and maps the 0x2B0-byte shared memory |
| `0x12DA10` | `RecursiveLock_TryLock` | as the lock, without waiting; it returns 1 for success where libctru returns 0 |
| `0x12DD38` | `ERRF_Throw` | sends 0x00010800 with a 0x80-byte record to err:f |
| `0x12F430` | `gspInit` | opens gsp::Gpu, takes the GPU right and sets up the interrupt queue |
| `0x12F748` | `gspSetEventCallback` | stores a callback for one of 7 GPU events; it also takes the lock and returns the old callback |
| `0x13C524` | `LightLock_Unlock` | negates the lock word and wakes one waiter (svc 0x22, type 0) if any |
| `0x13C578` | `LightLock_TryLock` | negates a positive lock word without waiting; it returns 1 for success where libctru returns 0 |
| `0x13C5A8` | `LightLock_Lock` | negates a positive lock word, or counts itself as waiting and waits on it (svc 0x22, type 1) |
| `0x13C860` | `dspInit` | opens dsp::DSP once and clears its state |
| `0x140804` | `RecursiveLock_Unlock_Thunk` | only a branch to `0x192C40`, itself a candidate |
| `0x1517C0` | `LightEvent_TryWait` | true at 1, or when it takes 0 back to -1 |
| `0x151810` | `LightSemaphore_Acquire` | takes one from the count, or counts itself at +4 and waits (svc 0x22); its count is always 1 |
| `0x1518C4` | `LightSemaphore_Release` | adds up to the maximum at +6 and wakes waiters (svc 0x22) |
| `0x154560` | `LightEvent_Clear_AptEvent` | `0x16209C`, itself a candidate, on the event at `0x6A4528`, which the APT parameter code waits on |
| `0x15456C` | `LightEvent_Wait_AptEvent` | `0x17A82C`, itself a candidate, on the event at `0x6A4528`, which the APT parameter code waits on |
| `0x16209C` | `LightEvent_Clear` | 1 to -2 under the lock at +4, 0 to -1 |
| `0x162168` | `threadCreate` | aligns the stack, stores the entry and argument on it and calls svcCreateThread (0x11D880) |
| `0x17A7F8` | `LightEvent_Init` | sets the state to -2 (cleared, sticky) or -1 (cleared, one-shot) |
| `0x17A82C` | `LightEvent_Wait` | returns at 1, takes 0 back to -1, otherwise waits (svc 0x22, type 1) |
| `0x17A900` | `LightEvent_Signal` | -1 to 0, -2 to 1 under the lock at +4, and wakes waiters (svc 0x22) |
| `0x192BE0` | `RecursiveLock_Lock` | locks unless the thread-storage tag at +4 is its own, then counts at +8 |
| `0x192C40` | `RecursiveLock_Unlock` | drops the count at +8; at 0 it clears the tag at +4 and unlocks |
| `0x1CC85C` | `LightEvent_Signal_Member` | `0x17A900`, itself a candidate, on the event at +4 of its argument |
| `0x1D67E8` | `ndspChnWaveBufClear` | marks each queued buffer done, clears the queue and its counts, adds 1 to the sync count and sets its flag |
| `0x1D9FD0` | `ndspiReadChnState` | one channel's pass of its loop: tests the sync count, swaps the halves of the sample position, then moves finished buffers to done |
| `0x1DCEC4` | `ndspChnWaveBufAdd` | appends a buffer to the queue under the lock and gives it the next sequence number, never 0; it does not test whether the buffer is already queued |

Camera commands go to the handle at `0x6B094C`. No service name is loaded for it, but of libctru's services only
`cam` has all four numbers (libctru's code leaves out the second one's parameter; its comment gives this header).
Azahar gives the four the same names, in its camera services only, but cannot settle which service the handle is for.

| Address | Candidate | Command |
|---|---|---|
| `0x154DE4` | `CAMU_GetSleepCamera` | `0x003c0000` |
| `0x154E20` | `CAMU_SetSleepCamera` | `0x003d0040` |
| `0x154E5C` | `CAMU_GetActivatedCamera` | `0x003b0000` |
| `0x154E98` | `CAMU_Activate` | `0x00130040` |

These are matched, and traced as the named functions are, but other functions compile to the same shape and no named
placed function calls them, so the `names` check does not accept a full name.

| Address | Candidate | Service | Command | Traced through |
|---|---|---|---|---|
| `0x12F7A8` | `GSPGPU_UnregisterInterruptRelayQueue` | `gsp::Gpu` | `0x00140000` | sends it |
| `0x13EF4C` | `GSPGPU_SaveVramSysArea_WithSession` | `gsp::Gpu` | `0x00190000` | `0x1541A4`, with the gsp session filled in |
| `0x162294` | `PTMU_GetStepHistory_CheckResult` | `ptm:u` | `0x000b00c2` | `0x17AD80`, then tests the result |
| `0x1635A0` | `Y2RU_SetRotation_CheckResult` | `y2r:u` | `0x00050040` | `0x17B2D8`, then tests the result |
| `0x1635BC` | `Y2RU_SetSendingU_CheckResult` | `y2r:u` | `0x00110102` | `0x17B314`, for the current process, then tests the result |
| `0x1635F8` | `Y2RU_SetSendingV_CheckResult` | `y2r:u` | `0x00120102` | `0x17B370`, for the current process, then tests the result |
| `0x163634` | `Y2RU_SetSendingY_CheckResult` | `y2r:u` | `0x00100102` | `0x17B3CC`, for the current process, then tests the result |
| `0x163670` | `Y2RU_SetReceiving_CheckResult` | `y2r:u` | `0x00180102` | `0x17B428`, for the current process, then tests the result |
| `0x1636AC` | `Y2RU_SetInputLines_CheckResult` | `y2r:u` | `0x001c0040` | `0x17B484`, then tests the result |
| `0x1636C8` | `Y2RU_SetInputFormat_CheckResult` | `y2r:u` | `0x00010040` | `0x17B4C0`, then tests the result |
| `0x1636E4` | `Y2RU_StopConversion_CheckResult` | `y2r:u` | `0x00270000` | `0x17B4FC`, then tests the result |
| `0x163700` | `Y2RU_SetOutputFormat_CheckResult` | `y2r:u` | `0x00030040` | `0x17B52C`, then tests the result |
| `0x163760` | `Y2RU_SetBlockAlignment_CheckResult` | `y2r:u` | `0x00070040` | `0x17B5D4`, then tests the result |
| `0x16377C` | `Y2RU_SetInputLineWidth_CheckResult` | `y2r:u` | `0x001a0040` | `0x17B610`, then tests the result |
| `0x1637D8` | `Y2RU_SetStandardCoefficient_CheckResult` | `y2r:u` | `0x00200040` | `0x17B688`, then tests the result |
| `0x1637F4` | `Y2RU_SetTransferEndInterrupt_CheckResult` | `y2r:u` | `0x000d0040` | `0x17B6C4`, then tests the result |
| `0x163810` | `Y2RU_SetAlpha_CheckResult` | `y2r:u` | `0x00220040` | `0x17B700`, then tests the result |
| `0x1CFD04` | `IRUSER_GetSendEvent_ToEvent` | `ir:USER` | `0x000b0000` | `0x1D5D98`, then stores the handle in the caller's event object |
| `0x1D55AC` | `IRUSER_GetReceiveEvent_ToEvent` | `ir:USER` | `0x000a0000` | `0x1D95D0`, then stores the handle in the caller's event object |
| `0x1D5D00` | `IRUSER_GetConnectionStatusEvent_ToEvent` | `ir:USER` | `0x000c0000` | `0x1D9648`, then stores the handle in the caller's event object |

### Names from Azahar

libctru has no function for these commands. The [Azahar](https://github.com/azahar-emu/azahar) emulator implements the
services and lists their commands by number and name (`src/core/hle/service`, read at `47578f8e`). Only its names are
used, with libctru's prefix for the service; `IRUSER_` is this project's, after `HIDUSER_`. A name is full when Azahar
also gives the command's parameters and they are the ones the header in the game's code counts.

| Address | Name | Service | Command | Traced through |
|---|---|---|---|---|
| `0x108C90` | `APT_SetScreenCapturePostPermission` | APT | `0x00550040` | sends it |
| `0x114FF0` | `GSPGPU_SetInternalPriorities` | `gsp::Gpu` | `0x001e0080` | sends it |
| `0x115420` | `APT_CancelLibraryApplet` | APT | `0x003b0040` | sends it; the flag is the one Azahar calls `app_exiting` |
| `0x122AB4` | `HIDUSER_GetGyroscopeLowCalibrateParam` | `hid:USER` | `0x00160000` | sends it |
| `0x122B88` | `NDMU_OverrideDefaultDaemons` | `ndm:u` | `0x00140040` | sends it |
| `0x151700` | `IRUSER_Disconnect` | `ir:USER` | `0x00090000` | sends it |
| `0x151730` | `IRUSER_FinalizeIrNop` | `ir:USER` | `0x00020000` | sends it |
| `0x151CAC` | `DSP_ForceHeadphoneOut` | `dsp::DSP` | `0x00200040` | sends it |
| `0x1CABE4` | `IRUSER_Disconnect_CheckResult` | `ir:USER` | `0x00090000` | `0x151700`, then tests the result |
| `0x1D5D98` | `IRUSER_GetSendEvent` | `ir:USER` | `0x000b0000` | sends it |
| `0x1D5DD4` | `IRUSER_ReleaseReceivedData` | `ir:USER` | `0x00190040` | sends it |
| `0x1D5E0C` | `IRUSER_InitializeIrNopShared` | `ir:USER` | `0x00180182` | sends it |
| `0x1D95D0` | `IRUSER_GetReceiveEvent` | `ir:USER` | `0x000a0000` | sends it |
| `0x1D960C` | `IRUSER_RequireConnection` | `ir:USER` | `0x00060040` | sends it |
| `0x1D9648` | `IRUSER_GetConnectionStatusEvent` | `ir:USER` | `0x000c0000` | sends it |
| `0x1D9684` | `IRUSER_SendIrNop` | `ir:USER` | `0x000d0042` | sends it |
| `0x5D0C60` | `APT_PreloadLibraryApplet` | APT | `0x00160040` | sends it |

For `DSP_ForceHeadphoneOut` Azahar's table and code agree with the game (0x20, one parameter); the header in its comment
(`0x00020040`) is a misprint.

For these Azahar has only the number and the name, so they are candidates and keep `FUN_<address>`. All are `ir:USER`'s.

| Address | Candidate | Command | Traced through |
|---|---|---|---|
| `0x13C47C` | `IRUSER_ClearSendBuffer_CheckResult` | `0x00040000` | `0x151760`, then tests the result |
| `0x151760` | `IRUSER_ClearSendBuffer` | `0x00040000` | sends it |
| `0x151790` | `IRUSER_ClearReceiveBuffer` | `0x00030000` | sends it |
| `0x1D9588` | `IRUSER_SendIrNopLarge` | `0x000e0042` | sends it; `0x1D5D44` calls it for more than 252 bytes and `IRUSER_SendIrNop` for the rest |

### Names from OoT3D's code

These send no command, so libctru has nothing to compare them with. zeldaret/oot3d names their counterparts in OoT3D
(`disassembly/oot3d.cfg`, read at `3a4fc4f`) but has no C for them. Each pair was compared instruction by instruction in
the two games' disassembly, and the name is used because the code does the same work in the same order on the same
fields. Of the 9,942 OoT3D functions compared, each counterpart is also the one that shares the most instructions with
its MM3D function (registers left out, rarer instructions weighted more). `GyroscopeReader_` is kept because OoT3D's
symbols have the class name (its constructor, `0x41B868`). Sizes are in instructions.

| Address | Name | OoT3D | Sizes | What agrees |
|---|---|---|---|---|
| `0x108518` | `GyroscopeReader_Ctor` | `0x41B868` | 126, 135 | builds 32 samples of 60 bytes, takes the accelerometer, enables the gyroscope, calls Reset, reads the first samples through ReadLocal into the same 1,936-byte frame, and counts the reader's users |
| `0x114870` | `GyroscopeReader_Reset` | `0x4230A4` | 79, 83 | the same constants (0.005, 0.03, 0.4, 0.01, 3.6, 0.0628319, 1.0) in the same fields; clears three rings of 255 entries; ends in the calibration set-up |
| `0x121F88` | `GyroscopeReader_ReadLocal` | `0x2FE0F0` | 422, 440 | the tick check, up to 32 samples, three axis calls, the direction, then the accelerometer's correction; OoT3D has the ring read inline |
| `0x12E0E4` | `GyroscopeReader_CalculateDirection` | `0x436354` | 112, 123 | turns the 3x3 matrix at +0x7F8 axis by axis with 1, 0.0001 and 2.999, then calls the next row's function |
| `0x13D0A4` | `OrthonormalizeDirection` | `0x2EA458` | 149, 133 | normalises the three rows and averages each with a cross product until their lengths reach the limit; called from the same place |
| `0x12E2B0` | `GyroscopeReader_CalculateGyroscopeAxisStatus` | `0x2FA5EC` | 108, 112 | the same fields from +0x854 to +0x8AC, a backward scan of a 256-entry ring and the 32nd-power weight |
| `0x12E46C` | `GyroscopeReader_ReviseDirection_Acceleration` | `0x4367DC` | 277, 297 | the same limits at +0x868 and +0x86C, default tables, cross products and rotation matrix; called from the same place in ReadLocal |
| `0x15BAB8` | `nngxRunCmdlist` | `0x311954` | 23, 23 | every instruction, apart from the addresses |
| `0x1369F4` | `nngxBindCmdlist` | `0x3120D4` | 86, 89 | finds the list by its id's low five bits, allocates it when missing (0x44 bytes, 0x3C in OoT3D), inserts it in order and stores it at +0x9C |

### Purpose known, name not known

| Address | What it does |
|---|---|
| `0x1144EC`, `0x122650` | read the gyroscope reader's and the touch panel reader's newest sample; candidates `GyroscopeReader_ReadLatest` and `TouchPanelReader_ReadLatest`, from zeldaret/3ds_sdk's declarations only; their OoT3D counterparts, `0x41B6C0` and `0x436C98`, have no name either |
| `0x114618` | sets the gyroscope reader's drift correction for a mode, kept at +0x785: +0x85C and +0x864 are 0.02 and 0.04 (mode 0), 0.01 and 0.02 (mode 1) or 0.005 and 0.01 (mode 2), and +0x860 is 100 |
| `0x108500`, `0x10850C` | set the gyroscope reader's flag at +0x854 (small speeds count as 0) and at +0x855 (drift is corrected) |
| `0x13F6F4`, `0x13F74C` | take the APT lock (the mutex at `0x6A453C`) and open its session; close the session and release the lock |
| `0x12DAC0`, `0x12DB28`, `0x13C7C0` | end a use of `cfg:s` and of `cfg:i`, closing the session with the last one; close one of these sessions |
| `0x13CAF0`, `0x192E1C` | report a failed result to `err:f`; the first ignores results of levels 1 and 7 |
| `0x14867C`, `0x1299A4` | the start and size of a video memory bank |
| `0x136B5C` | empties the bound GPU command list |
| `0x180AEC`, `0x1486E4`, `0x16AE84`, `0x1368B4` | add a DMA (0), command list (1), display transfer (3) or texture copy (4) request to the bound list; `0x148FAC` sends the next request through `GX_*` |
| `0x15CCB4`, `0x15CC28` | take the oldest entry of a message queue, waiting for one or not |
| `0x182468`, `0x16BC0C` | add an entry to a message queue, waiting for room or not |
| `0x151B44` | waits once for a thread to end |
| `0x10590C` | returns how much memory the process has committed (`svc 0x3A` on its resource limit) |
| `0x105960` | grows or shrinks the linear heap to a size (`svcControlMemory`; base and size at `0x6A403C`) |
| `0x13C6C8`, `0x5D0B10` | reserve an address range and map shared memory there (`svc 0x1F`); the second passes read and write access to `0x5C700C`, which does it |
| `0x12DA54`, `0x1C1254` | unmap shared memory (`svc 0x20`), release its range and close its handle |
| `0x151994`, `0x162278`, `0x1218F0` | reserve an address range, first fit in a list of blocks; the same in the pool at `0x7B2E14`; release a range of that pool |
| `0x13C9BC` | calls up to 8 callbacks, then unloads the DSP program (`0x151C84`) |
| `0x12FEFC`, `0x12FFA8`, `0x5D07FC`, `0x5D0B24` | prepare to jump to the HOME Menu, prepare to start a system applet, preload a library applet, prepare to start one: each sends its `APT_*` request under the APT lock, every 10 ms while the service is busy |
| `0x1246D8` | prepares to close the application the same way, and reports a failure |
| `0x12DB88`, `0x12DC04` | open `cfg:s` and `cfg:i` through `0x13C804` and count their users, as `cfguInit` does `cfg:u` |
| `0x13C804` | starts the service manager and opens a session to a named service |
| `0x1D5D44` | sends through `IRUSER_SendIrNop`, or `0x1D9588` for more than 252 bytes, and reports a failure |
| `0x1D016C` | releases the infrared packets that have been read, when connected |
| `0x13FCD8`, `0x13FCC4` | save which cameras are on and turn them off; turn them on again (`0x13FD48`) when the argument is not 0 |
| `0x124488` | shuts the application down: prepares to close through APT, retrying while it is busy, closes, then exits the process (`svc 0x03`) |
| `0x108314` | stores the main thread's thread-storage address at `0x6A4050` |
| `0x121904` | clears a new thread's 16 storage slots |
| `0x121950` | fills a new thread's C++ exception globals (thread storage +0x60, pointer at +0x5C) as `__cxa_get_globals` (`0x1002AA`) does |
| `0x15AF6C` | returns the address of that pointer; `__cxa_get_globals` calls it |
| `0x108880`, `0x1542A4` | add an entry to a linked list under a lock; the second keeps its list in order of the word at +0x10 |
| `0x123650` | waits for the event the GPU interrupt object holds at +0x64 |
| `0x137634` | waits until a frame counter changes: the one at `0x7B2854` for 0x400, `0x7B2858` for 0x401, both for 0x402 |
| `0x12F7D0`, `0x12F7E0` | take and release the graphics library's lock (`0x7C0F50`) |
| `0x1D688C`, `0x1D698C` | set a sound voice's state, clearing its buffers for state 1; queue a buffer on one of a group's voices |
| `0x1D9860`, `0x1D67C0` | free a sound voice: stop it and unlink it from the list in priority order; the same on the list at `0x7C2D58` |
| `0x1DE188` | sets a sound voice's priority (0 to 0x7FFF) and moves it in that list |
| `0x1D0344` | passes mixed sound to the callback of one effect bus (`0x1D649C`), when its flag is set |
| `0x1C18FC`, `0x1D649C` | set the callback of one of two mixes, or turn it off for NULL; pass the mix's four channels of 160 samples to it |
| `0x1D0360`, `0x1D0404`, `0x1CB900` | put an effect of the first or second kind on a mix, removing the ones there; remove both |
| `0x1D63BC` | passes a mix's four channels to its effect |
| `0x193008`, `0x1C1608` | give an effect index 0 or 1, if no other of its kind has it (`0x7C16F8`) |
| `0x1BD4CC`, `0x1BD508`, `0x1BD534`, `0x198DE0`, `0x19926C`, `0x19944C`, `0x1BD798`, `0x60D1E8` | read a sound archive: find an id's entry in its block of information; copy what the entry leads to |
| `0x1CDC1C`, `0x60CDBC` | copy the two records of a wave's channel |
| `0x114338`, `0x1143B0` | bit 0 of byte 1, and byte 2, of configuration block `0x130000`; 0 when bit 0 of the shared page's byte at `0x1FF80014` is set |
| `0x148A14` | waits while the byte at `0x7B2711` is set, and calls a function if that takes longer than a limit in system ticks |
| `0x12F814`, `0x13F3C4` | answer a sleep query; clear the flag at `0x6A3E14`, and answer with 0 when asked to |
| `0x19410C`, `0x140600` | take or look at the first entry of one of three queues; call `0x1561F0` under a lock |

| `0x12308C`, `0x123414` | set the stereo camera from the scene camera's view matrix: the second inverts it and gives the camera's position and three unit axes, the first stores them |
| `0x1230DC`, `0x122FE8`, `0x122EFC` | work out the two eyes' projection and view matrices from that camera, a depth and the 3D slider (`0x1FF81080`, in the shared page); the second builds a projection matrix and the third turns it for the screen |

The stereo camera's five functions are the SDK's by their place: they follow the service functions (`HIDUSER_*`, `NDMU_*`,
`srvReceiveNotification`) and end where the C++ library starts (`0x123548`), only the first and `0x1230DC` are called from
outside, and `0x12308C` matches with RVCT 4.1 and not with 5.04.

The sound archive's reader is in `src/sdk/sound_archive.cpp` and the files next to it. Its functions match with RVCT 4.1,
and nine of them do not with 5.04: `0x199118`, `0x1BD708`, `0x1BD734`, `0x1BD758`, `0x1CDC1C`, `0x1D1DFC`, `0x60C27C`,
`0x60CDBC` and `0x60D1E8`.

The graphics library's own functions reach the GPU only through these lists. libctru has no counterpart to compare
them with.

### Not the SDK's

These only take a lock, so the call graph alone cannot tell them from the SDK's. Their callers do.

| Address | What it does | Whose |
|---|---|---|
| `0x192C18`, `0x60A020`, `0x60A15C`, `0x116DB8` | set a heap block's tag, find a block by its key and count a user, a block's size, the largest value over the blocks | the game's heap, whose blocks record the source line that asked for them (`fileUtility.cpp`, `fileEntity.cpp`) |
| `0x1345CC`, `0x136240`, `0x146360`, `0x159408` | set or read the movie player's state (+8), read its word at +0x170 | `MoviePlayer.cpp`'s object |
| `0x16B574`, `0x16B5AC` | the number of queued movie frames; drop the oldest | the movie player, or a video library under it |
| `0x155C90`, `0x166718` | collect finished command lists of the sound thread; wait for one | the sound library over the driver, which plays the `.bcsar` archives (`src/sound/`) |
| `0x155D84` | sets a buffer under a lock while the sound starts | the same |
| `0x1D0D28`, `0x1D0F8C`, `0x1DE6E0` | stop, feed or set the priority of a sound's group of voices | the same |

## Progress categories

The `sdk` category is a lower bound. Pure-logic SDK code (graphics command builders, other input
readers, containers) that the game also calls directly, or that only a data table reaches,
stays `game` until a name or a better rule finds it. ARM's runtime library is the third category
([`runtime_library.md`](./runtime_library.md)).
