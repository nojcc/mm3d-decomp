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

The SDK is linked in among the game's own objects, not as one block. A lower bound: functions that
contain a system call (`svc`) or read the thread-local-storage register
(`mrc p15, 0, rX, c13, c0, 3`), which game code does not do directly.

- **262 functions, 62,172 bytes** with their literal pools, 60,500 bytes of code (about 1% of
  `.text`).
- Most lie between `0x00103ec8` and `0x001dfa68`, in clusters (for example `0x00103ec8`–`0x0010a244`,
  `0x0012d64c`–`0x00130324`, `0x0014c104`–`0x00154ed4`, `0x001d536c`–`0x001d9860`); 24 more lie
  between `0x005c69a4` and `0x005d0cfc`.
- Pure-logic SDK code (graphics command builders, input readers, containers) has neither marker,
  so the real total is larger. The image holds no `nn::` strings to find it with.

## Progress categories

The progress report puts these 262 functions in their own category, `sdk`, so the game's
percentage leaves them out (`tools/progress_categories.py`, which applies the rule above to every
ARM function's code, not its literal pools). It is a lower bound: SDK code with neither marker
still counts as `game` until a better classifier finds it. ARM's runtime library is the third
category ([`runtime_library.md`](./runtime_library.md)).
