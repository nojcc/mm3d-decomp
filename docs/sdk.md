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
  shipped the SDK as prebuilt libraries, so this is expected. Matching SDK functions would need a
  second compiler setting per function.
- **No free progress.** No OoT3D SDK function compiles to an MM3D function exactly, and there are
  too few of them to matter.

## How much of the image is SDK

The SDK is linked in among the game's own objects, not as one block, and the image holds no
`nn::` strings or mangled `nn` names to find it by. `tools/progress_categories.py` finds it from
markers and the call graph; its counts, all code bytes (without literal pools):

```bash
python3 tools/progress_categories.py --stats
```

| Set | Functions | Code bytes |
|---|---|---|
| contain an `svc` or read the TLS register (`mrc p15, 0, rX, c13, c0, 3`) | 262 | 60,500 |
| of them, the game's own (below) | 21 | 24,152 |
| of them, only system calls the SDK's inline wrappers make | 91 | 25,676 |
| of them, a strong marker | 150 | 10,672 |
| named as the SDK's | 11 | 4,800 |
| **seeds** (strong markers and named) | **161** | **15,472** |
| **`sdk` category** (the seeds and the closure) | **176** | **18,220** |

**The marker alone is not proof.** The first version of this page counted all 262 as SDK. But
the SDK's header-inline wrappers compile system calls into the game's own code: `Game_Loop` and
`Play_Main` sleep with `svc 0x0A` (SleepThread), `Actor_UpdateAll` reads the tick with
`svc 0x28` (GetSystemTick). So:

- **The game's own** functions are never SDK: those a location string anchors to a game source
  file, those the project names (except the SDK's names, below), and every function whose code
  reaches one of them (calls, branches to, takes the address of), transitively, since the SDK
  does not call the game. 21 of the 262 are such.
- **Inline system calls** (SleepThread 0x0A, ReleaseMutex 0x14, SignalEvent 0x18, ClearEvent
  0x19, CloseHandle 0x23, WaitSynchronization1 0x24, GetSystemTick 0x28) do not make a seed. The
  21 game functions use these and no others.
- **Strong markers** do: any other system call, or the TLS read (an IPC request, `svc 0x32`,
  builds its command in the thread-local buffer; 122 functions have both).
- **Named** SDK functions are seeds whoever calls them: an `nn` C name (`nngxRunCmdlist`), a
  method of an `nn::hid` class the project names functions after (`GyroscopeReader_*`,
  `TouchPanelReader_*`, [`motion.md`](./motion.md), [`ui.md`](./ui.md)), a mangled `nn::` name,
  or a function that loads a string naming `nn::` (none in USA 1.1).

From the seeds, the closure ([`runtime_library.md`](./runtime_library.md), "How each function is
classified") adds the functions only SDK or runtime code reaches: 15, among them the HID ring
buffer readers (`0x1306DC` takes up to 32 gyroscope samples, `0x130568` up to 7 touch samples)
and the gyroscope's calibration and matrix code.

Spot check of 10 added functions, picked at random (seed 5) and read in the disassembly:

| Function | Reached from | What it does | SDK? |
|---|---|---|---|
| `0x108A54` | an IPC seed | calls two optional callbacks from a global table | plausible |
| `0x11469C` | `GyroscopeReader_Reset` | guarded one-time setup of the reader's default parameters | yes |
| `0x122780` | `0x11469C` only | copies the 0x48-byte parameter block | yes |
| `0x12A0F4` | an SDK seed | virtual call with the return address set to an `svc` stub | yes |
| `0x12E958` | `GyroscopeReader_ReadLocal` | reads the raw samples through the reader's objects | yes |
| `0x12EA1C` | `GyroscopeReader_ReadLocal` | scales 16-bit samples to floats | yes |
| `0x130568` | `TouchPanelReader_ReadLatest` | reads up to 7 entries of a shared-memory ring | yes |
| `0x1306DC` | `GyroscopeReader_ReadLocal` | the same for up to 32 entries | yes |
| `0x13C578` | an SDK seed | atomic decrement-if-positive (`ldrex`/`strex`): a semaphore's try-acquire | yes |
| `0x13CF28` | `0x12E958` only | subtracts the calibration offsets from a 3-axis sample | yes |

An earlier version of the closure failed this check, and the rules above are what fixed it:
seeded with every `svc`, it reached `Game_Loop` and the whole game; with only the anchored and
named game functions as a barrier, it still added game code behind functions with an inlined
`CloseHandle`, and behind ARM rows that hold two functions (an IPC wrapper at `0x1D9684` whose
row runs on into the code after it). A reference from such a row no longer counts.

## Progress categories

The `sdk` category is a lower bound. Pure-logic SDK code (graphics command builders, other input
readers, containers) that the game also calls directly, or that only a data table reaches,
stays `game` until a name or a better rule finds it. ARM's runtime library is the third category
([`runtime_library.md`](./runtime_library.md)).
