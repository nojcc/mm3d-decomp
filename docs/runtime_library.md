# ARM's runtime library in MM3D's code

Grezzo compiled all of the game's own code as ARM ([`compiler.md`](./compiler.md)). The image's
Thumb functions are the compiler's own libraries, linked in: ARM's C library (printf, scanf,
stdio, strings, multibyte and locale), the C++ ABI's helpers (array construction and deletion,
static guards, the constructor table), and Rogue Wave's C++ standard library, which RVCT ships
as its libcxx (`std::string`, `std::locale` and its facets, the message catalogs, `__rw_throw`).
The library was built for ARMv4T/v5TE with `-Ospace`, not with the game's flags, so it is not
code to match: the progress report counts it apart, in its own `runtime` category
(`tools/progress_categories.py`).

Addresses are USA 1.1. Everything here was read from the image, not run.

## How each function is classified

`tools/callgraph.py` finds every way code and data reach each function's entry: calls, tail
branches, veneers, address-takes, literal-pool pointers, and pointers in data tables. From the
named routines (below) as seeds, `tools/progress_categories.py` grows the `runtime` and `sdk`
categories together to a fixed point ([`sdk.md`](./sdk.md) has the SDK's seeds): a function
joins when every reference to it comes from a function already in one, none comes from a data
table, and it is not one of the game's known functions. A Thumb function or a veneer joins
`runtime`; an ARM function joins `runtime` when only the runtime reaches it, and `sdk` when the
SDK does too. A reference from an ARM piece that probably holds two functions (code after a
literal pool that nothing in the piece branches to) does not count, since it may come from the
neighbour.

Each Thumb function is in one tier:

- **named:** identified as a specific routine with confidence `confirmed` in
  `config/us/runtime_library.csv`: what it computes, plus a distinguishing constant, argument
  shape or tie to another confirmed routine (`srand`'s multiplier 69069 and 55-entry table;
  `ferror`'s flag bit 0x80; `operator new`'s new-handler loop; `__cxa_vec_new2` writing the ARM
  array cookie `{size, count}`; `__rw_throw_proc` as the default value of the throw-handler
  pointer).
- **internal:** not named, but in `runtime` by the closure: nothing in the game reaches it
  except through the library.
- **unknown:** neither: reached from game code with no confirmed name, from a data pointer, or
  from nowhere found.

Confirmed library is named plus internal, and only those are in the `runtime` category, with the
ARM functions the closure adds. A `probable` name in the CSV (the role is clear but the exact
RVCT name is a guess) is shown in the tables below and counts for nothing.

What the library reveals about the build:

- **Probably no C++ exceptions.** No Thumb function was found that decodes unwind opcodes or
  uses the `_URC_` codes, and `__rw_throw` ends in a handler that prints and aborts, which
  suggests the game was built with exceptions off. An unwinder in ARM code is not ruled out.
- **Single-threaded guards.** `__cxa_guard_acquire` (`0x303484`) only tests and sets the guard
  word; 733 game functions call it.
- **Static constructors** run from a table of 144 self-relative entries walked by
  `__cpp_initialize__aeabi_` (`0x1009E0`).

## The function table

The table first had one row for several library routines wherever something reached them only
through a veneer, a callback or a call from a neighbour, and four rows starting inside a routine.
`tools/gen_functions.py`'s Thumb library step now splits them
([`function_table.md`](./function_table.md)), so each routine has its own row. Four routines
read from the disassembly are still inside their neighbours' rows, because nothing in the bytes
reaches them: `0x100272` and `0x10028C` (the emergency exception buffer), `0x1013C8`
(`_terminateio`) and `0x2FF220` (`__printf`'s format reader).

## The library's ARM routines

The library also has ARM code. The ones only the runtime reaches are in `runtime` by the closure.
ARM routines the game reaches are in `runtime` only when `config/us/runtime_library.csv` names them
with confidence `confirmed`, the same as Thumb seeds:

- **The C library's hard-float math:** `__hardfp_sinf` (`0x22A19C`), `__hardfp_cosf` (`0x22A024`),
  `__hardfp_acosf` (`0x22DE58`) and `__hardfp_atan2f` (`0x1E4D68`). armlink placed them among the
  game's code, not in the library's block, but they set `errno` through `__set_errno`
  (`0x10065E`) and share the library's helpers: the argument reduction `__mathlib_rredf2`
  (`0x1BDD44`), `__ARM_fpclassifyf` (`0x1C6A90`) and `__mathlib_flt_underflow` (`0x1C6ABC`).
  `__hardfp_tanf` (`0x1CE440`), `__hardfp_expf` (`0x1808BC`) and `__hardfp_powf` (`0x1CDCE0`) share the helpers too,
  and each is known by its constants: 2/pi and pi/2 in parts, ln 2 / 4 in two parts, and 32 / ln 2 with a log
  table. Nothing else calls the helpers, so all three are the library's. `__hardfp_fmodf` (`0x224454`) corrects
  the sign of the IEEE remainder `_frem` (`0x149624`) gives.
- **Memory and strings, hand-written:** `__aeabi_memcpy` (`0x30009C`) and `__aeabi_memcpy4` (`0x1F26D8`),
  `__aeabi_memmove` (`0x302CD8`) and `__aeabi_memmove4` (`0x14C21C`), `__aeabi_memclr` (`0x16E4E0`),
  `__aeabi_memclr4` (`0x300304`) and `__aeabi_memset` (`0x137EAC`), which branch into one another; `memcpy`
  (`0x2413D8`) and `memmove` (`0x2413E4`), which call the ABI ones and return the destination; and `strlen`
  (`0x302828`), `strcpy` (`0x302928`), `strcmp` (`0x302D84`) and `strncmp` (`0x2412DC`), which look for the zero
  byte a word at a time with `uqsub8`, an instruction armcc does not write from C.
- **Integer arithmetic the ABI names:** `__aeabi_idivmod` (`0x3020C4`), `__aeabi_uidivmod` (`0x1D8820`, which branches
  into it), `__aeabi_uldivmod` (`0x182558`), `__aeabi_ldivmod` (`0x19A38C`), `__aeabi_lmul` (`0x300BC4`) and
  `__aeabi_llsl` (`0x302650`); and printf's division by 10, `__rt_udiv10` (`0x30001C`) and `_ll_udiv10`
  (`0x300158`).
- **Others:** `__aeabi_atexit` (`0x303498`, a no-op), `__ARM_fpclassify` (`0x30052C`) and `frexp` (`0x61BA80`).

Still `game`: the allocator behind `0x2FF594` and `0x300238` (probably `malloc` and `free`) and `abort` (`0x2FF57C`, one
branch to `0x1622EC`), which may be Nintendo's retargeting of the library rather than ARM's, and scanf's number
conversions (`0x3022F0`, `0x61B7C8` and the extended-precision helpers at `0x3004CC`), which only unconfirmed Thumb code
reaches.

## The classification

Regenerate with `python3 tools/runtime_library.py`; `tools/check.py` fails if this section is
stale.

<!-- generated by tools/runtime_library.py: do not edit by hand -->

### Thumb functions

| Tier | Functions | Code bytes |
|---|---|---|
| named | 47 | 3956 |
| internal | 18 | 1950 |
| unknown | 201 | 17700 |
| **all Thumb** | **266** | **23606** |

Confirmed library (named and internal): **65 of 266** Thumb functions, 5906 of 23606 code bytes. Still unknown: **201**.

### ARM functions

**43** ARM functions, 9212 code bytes, are in `runtime`: library routines named in config/us/runtime_library.csv, and ARM code only the runtime reaches. Of the 29 ARM functions that only Thumb code reaches, 7 are `runtime`, 1 `sdk` and 21 stay `game` (a Thumb function that reaches them is not confirmed library).

| Address | Code bytes | Reached from | Role |
|---|---|---|---|
| `0x00129eac` | 76 | 1 ARM runtime |  |
| `0x00137eac` | 16 | 15 ARM game | `__aeabi_memset`: ARM: spreads the byte in r2 over a word and branches to __aeabi_memclr's second instruction; arguments in the ABI's order (dst, n, value) |
| `0x00149624` | 252 | 1 ARM runtime | `_frem`: ARM: the IEEE remainder of two floats held in core registers, by shift and subtract; its only caller is __hardfp_fmodf |
| `0x00149720` | 40 | 1 ARM runtime |  |
| `0x0014c21c` | 128 | 2 ARM game | `__aeabi_memmove4`: ARM: __aeabi_memmove's word-aligned form: a tail branch to __aeabi_memcpy4 unless dst overlaps src from above, then a backward 16-byte block copy that 0x302cd8 also enters |
| `0x0016e4e0` | 64 | 26 ARM game | `__aeabi_memclr`: ARM: stores zero bytes and a halfword to align r0 to a word, then tail-branches to the word-aligned clear at 0x300308 (__aeabi_memclr4); hand-written RVCT library code, 26 game callers |
| `0x001808bc` | 560 | 2 ARM game | `__hardfp_expf`: ARM: the C library expf: x * 5.7707801 (4/ln 2) rounded, less n * (0.17327881 + 7.9865e-6) (ln 2 / 4 in two parts), a 1, 1/2, 1/6, 1/24 polynomial, a 4-entry table, and __set_errno(ERANGE) out of range |
| `0x00182558` | 752 | 4 ARM game, 1 ARM runtime | `__aeabi_uldivmod`: ARM: unsigned 64-bit division: clz normalisation, a 16-entry reciprocal table and Newton steps; quotient in r0:r1, remainder in r2:r3 |
| `0x0019a38c` | 116 | 14 ARM game, 1 ARM sdk | `__aeabi_ldivmod`: ARM: signed 64-bit division: makes both operands positive, calls __aeabi_uldivmod, restores the signs of quotient and remainder |
| `0x001bdd44` | 324 | 3 ARM runtime | `__mathlib_rredf2`: ARM: float argument reduction by pi/2; returns -1 for Inf and NaN, else the quadrant; its only callers are __hardfp_sinf, cosf and tanf |
| `0x001c6a90` | 44 | 5 ARM runtime | `__ARM_fpclassifyf`: ARM: classifies a float by its exponent and mantissa bits into the library's FP_ categories; called only by the library's float math |
| `0x001c6abc` | 16 | 5 ARM runtime | `__mathlib_flt_underflow`: ARM: returns a tiny constant squared to raise the underflow flag; called only by the library's float math |
| `0x001cdce0` | 1888 | 6 ARM game | `__hardfp_powf`: ARM: the C library powf: two floats; a 16-entry log2 table (46.171875 = 32/ln 2 in two parts), then exp2, with the special cases and __set_errno the standard asks for |
| `0x001ce440` | 432 | 5 ARM game | `__hardfp_tanf`: ARM: the C library tanf: __mathlib_rredf2 for large arguments, else 2/pi and pi/2 in parts; -1/t for odd quadrants; __set_errno for infinities |
| `0x001d2000` | 16 | 1 ARM runtime |  |
| `0x001d2018` | 88 | 5 ARM game | `__aeabi_l2f`: ARM: signed 64-bit integer to float: takes the sign from r1's top bit, makes the value positive, shifts it by its leading zeroes and rounds to even |
| `0x001d8820` | 48 | 45 ARM game | `__aeabi_uidivmod`: ARM: unsigned division by the shift-and-subtract ladder inside __aeabi_idivmod (0x3020c4), which it branches into; quotient in r0, remainder in r1 |
| `0x001e4d68` | 628 | 31 ARM game | `__hardfp_atan2f`: ARM: the C library atan2f for --fpu hard-float: two float arguments, quadrant results from +-pi/2 and +-pi constants, y/x through __ARM_fpclassifyf (0x1c6a90) and __mathlib_flt_underflow (0x1c6abc) when the quotient is subnormal |
| `0x001f26d8` | 116 | 100 ARM game, 2 ARM runtime, 3 ARM sdk | `__aeabi_memcpy4`: ARM: word-aligned copy in 32-byte LDM/STM blocks with PLD prefetch, then 16, 8, 4, 2 and 1-byte tails; hand-written RVCT library code, 105 game callers |
| `0x00224454` | 216 | 6 ARM game | `__hardfp_fmodf`: ARM: the C library fmodf: the IEEE remainder from _frem (0x149624), corrected to x's sign by adding \|y\|; __set_errno(EDOM) and 0/0 for an infinite x or zero y |
| `0x0022a024` | 376 | 304 ARM game | `__hardfp_cosf`: ARM: the C library cosf for --fpu hard-float: polynomial on reduced arguments, __mathlib_rredf2 (0x1bdd44) for large ones, and __set_errno (0x10065e, EDOM) for infinities; include/functions.h declares it as cosf |
| `0x0022a19c` | 456 | 309 ARM game | `__hardfp_sinf`: ARM: the C library sinf for --fpu hard-float: polynomial on reduced arguments, __mathlib_rredf2 (0x1bdd44) for large ones, __ARM_fpclassifyf and __mathlib_flt_underflow for tiny ones, and __set_errno (0x10065e, EDOM) for infinities; include/functions.h declares it as sinf |
| `0x0022de58` | 300 | 13 ARM game | `__hardfp_acosf`: ARM: the C library acosf for --fpu hard-float: pi/2 and pi as two-part constants (1.5703125 + 4.84e-4, 3.140625 + 9.68e-4), sqrt((1-\|x\|)/2) for \|x\| >= 0.5, and __set_errno (0x10065e, EDOM) outside [-1, 1] |
| `0x002412dc` | 236 | 1 ARM game | `strncmp`: ARM: strcmp's word-at-a-time uqsub8 compare with a count in r2, 0 when the count runs out |
| `0x002413d8` | 12 | 1 Thumb game | `memcpy`: ARM: push {r0, lr}, __aeabi_memcpy, pop {r0, pc}: the C function over the ABI one, returning dst; the Thumb library calls it |
| `0x002413e4` | 12 | 1 Thumb game | `memmove`: ARM: push {r0, lr}, __aeabi_memmove, pop {r0, pc}: the C function over the ABI one, returning dst |
| `0x0030001c` | 44 | 2 Thumb game | `__rt_udiv10`: ARM: unsigned division by 10 by shifts and adds, remainder in r1; the integer printf formatter and the %e/%f formatter call it |
| `0x0030009c` | 136 | 81 ARM game, 2 ARM runtime, 2 Thumb game, 1 Thumb runtime | `__aeabi_memcpy`: ARM: hand-written (conditional byte copies until r0 is word-aligned, then a tail branch to __aeabi_memcpy4 when r1 is too, else a word loop); takes dst, src, n and returns nothing |
| `0x00300158` | 220 | 2 Thumb game | `_ll_udiv10`: ARM: the same division by 10 on 64 bits; _printf_longlong_dec's digit loop and _fp_digits call it |
| `0x00300304` | 84 | 97 ARM game, 1 ARM sdk, 3 Thumb game | `__aeabi_memclr4`: ARM: hand-written clear in 32-byte conditional stmia blocks, then 16, 8, 4, 2 and 1-byte tails; its second instruction is where __aeabi_memclr and memset join it |
| `0x0030052c` | 60 | 2 Thumb game | `__ARM_fpclassify`: ARM: __ARM_fpclassifyf for a double; the two floating-point printf formatters call it |
| `0x00300bc4` | 24 | 1 Thumb game, 1 Thumb runtime | `__aeabi_lmul`: ARM: the low 64 bits of a 64-bit product (umull and two mla) |
| `0x00300da8` | 4 | 1 Thumb runtime |  |
| `0x003020c4` | 540 | 70 ARM game, 2 Thumb game | `__aeabi_idivmod`: ARM: signed division returning quotient in r0 and remainder in r1 by an unrolled shift-and-subtract ladder, the RVCT library routine armcc calls for / and % on ints; 72 game callers |
| `0x00302650` | 40 | 1 ARM game, 1 Thumb game | `__aeabi_llsl`: ARM: 64-bit left shift by r2, with the case of 32 and up |
| `0x00302828` | 92 | 20 ARM game, 4 ARM sdk, 4 Thumb game, 1 Thumb runtime | `strlen`: ARM: hand-written; word-at-a-time with uqsub8 against 0x01010101 for the zero byte, returns the length |
| `0x00302928` | 100 | 1 ARM game, 1 Thumb game, 1 Thumb runtime | `strcpy`: ARM: hand-written; copies words while uqsub8 finds no zero byte, then bytes up to and with the zero; returns dst |
| `0x00302cd8` | 172 | 3 ARM game, 1 ARM runtime, 2 Thumb game | `__aeabi_memmove`: ARM: hand-written; a tail branch to __aeabi_memcpy unless dst overlaps src from above, then copies backwards |
| `0x00302d84` | 240 | 30 ARM game, 1 Thumb game | `strcmp`: ARM: hand-written; word-at-a-time compare with uqsub8 against 0x01010101 for the end of the string |
| `0x00303498` | 4 | 41 ARM game, 2 Thumb game, 1 Thumb runtime | `__aeabi_atexit`: ARM: a lone BX LR, the C++ ABI's destructor registration made a no-op; it sits in the library's block right after __cxa_guard_acquire (0x303484), and the game's static constructors (__sti units, 44 of them) call it with (object, destructor, &__dso_handle) |
| `0x0038e940` | 4 | 1 ARM runtime |  |
| `0x0061ba80` | 172 | 1 ARM game | `frexp`: ARM: returns the double with its exponent set to 0x3FE and stores the exponent through r2, scaling subnormals by 2^54 first |
| `0x0061cf74` | 64 | 1 ARM runtime |  |

### Named

| Address | Routine | Reached from | Evidence |
|---|---|---|---|
| `0x00100048` | `srand` | 1 ARM game | Fills a 55-word additive-generator table from the seed with LCG multiplier 69069 and sets two lag pointers 24 apart; game boot calls it with the svc 0x28 tick. 0x100074 = srand(1) |
| `0x00100084` | `printf` | 1 ARM game | Varargs wrapper passing format and stdout (FILE at 0x7cb1e8) with a va_list to _printf_char_file (0x2ff1a8) |
| `0x001000a0` | `ferror` | 1 Thumb runtime | Returns the stream's error flag bit 0x80; called by _printf_char_file after printing to decide whether to return EOF |
| `0x001000a8` | `fputc` | 1 Thumb runtime | Stores a byte at the buffer pointer if count > 0, else calls the buffer-flush routine 0x2ff264; it is the output callback _printf_char_file hands to the printf core |
| `0x001000c8` | `mbrtowc` | 9 ARM game, 1 Thumb runtime | (pwc, s, n, ps): feeds bytes to the locale step 0x2ff530, -2 if incomplete, errno 4 (EILSEQ) on bad byte, stores wchar, returns bytes used or 0 for NUL |
| `0x0010016a` | `mbsinit` | 9 ARM game | Returns 1 if the state pointer is NULL or the state word is zero; shares its 9 ARM callers with mbrtowc and mbrlen |
| `0x0010017c` | `mbrlen` | 9 ARM game | (s, n, ps): calls mbrtowc(NULL, s, n, ps or the internal state); the internal-state fetch is a weak call stubbed to NOPs |
| `0x00100240` | `strcat` | 1 ARM game, 1 Thumb runtime | Finds the NUL at the end of dst then copies src byte by byte including its NUL; returns dst |
| `0x001002f8` | `__aeabi_vec_dtor_cookie` | 1 Thumb runtime | If the array is non-NULL, reads element size and count from the 8-byte cookie before it and calls __aeabi_vec_dtor; called by __aeabi_vec_delete |
| `0x0010030c` | `swprintf` | 15 ARM game | (ws, n, fmt, ...): wide printf into a 16-bit buffer bounded at ws+n-1 chars, writes the terminating NUL, returns -1 when the output reached n |
| `0x00100358` | `strstr` | 2 ARM game | For each haystack position compares against the needle; returns the position when the needle ends, NULL when the haystack ends |
| `0x00100380` | `wcscpy` | 12 ARM game | Copies 16-bit characters up to and including the NUL; returns dst |
| `0x0010039c` | `__aeabi_vec_dtor` | 14 ARM game, 1 Thumb runtime | (array, dtor, size, count): calls dtor on elements in reverse order and returns array-8, the cookie address; has an ARM-to-Thumb veneer at 0x100394 |
| `0x0010048a` | `wcslen` | 15 ARM game | Counts 16-bit characters up to the NUL |
| `0x001005ac` | `memcmp` | 4 ARM game | Compares word-at-a-time when both pointers are aligned, then byte-wise, returning the first byte difference; never stops at NUL |
| `0x00100620` | `sprintf` | 11 ARM game | (buf, fmt, ...): calls _printf_char_common with output callback _sputc (0x300130), then writes the terminating NUL with _sputc |
| `0x0010065e` | `__set_errno` | 3 ARM game, 7 ARM runtime | Stores its argument into errno via the errno-address routine 0x2ff570; the math routines pass it 1 (EDOM) and 2 (ERANGE) |
| `0x0010066c` | `strtol` | 1 Thumb game | Skips ctype spaces, handles sign, calls the unsigned core 0x1006dc, and on overflow sets errno 2 (ERANGE) and returns 0x7fffffff or 0x80000000 |
| `0x00100784` | `strncat` | 1 ARM game | Appends at most n bytes of src at dst's NUL, stopping at src's NUL, and terminates; returns dst |
| `0x001007b0` | `__aeabi_vec_ctor_nocookie_nodtor` | 103 ARM game, 2 ARM sdk | (array, ctor, size, count): calls ctor on each element in forward order and returns the array; 95 ARM callers |
| `0x001007d2` | `__aeabi_vec_cctor_nocookie_nodtor` | 3 ARM game | (dst, src, size, count, cctor): calls cctor(dst, src) pairwise if cctor is non-NULL, returns dst |
| `0x0010099c` | `wcsncpy` | 1 ARM game | Copies exactly n 16-bit chars, padding with zeros after src's NUL; returns dst |
| `0x001009b8` | `wcsncmp` | 2 ARM game | Compares up to n 16-bit chars stopping at the first NUL or difference; returns the difference |
| `0x001009e0` | `__cpp_initialize__aeabi_` | 1 ARM game | Walks a table of 144 self-relative words (0x64aae8 to 0x64ad28) calling each target; RVCT's relative init_array runner for static constructors |
| `0x00100a04` | `vsnprintf` | 1 Thumb runtime | (buf,size,fmt,va): end=buf+size-1, calls _printf_char_common with the _snputc callback at 0x100a3c (bounded store), then NUL-terminates via _sputc. |
| `0x00100bb8` | `sscanf` | 1 Thumb runtime | Varargs; sets up a string source (length -1) with _sgetc/_sbackspace callbacks and calls __vfscanf_char then __vfscanf. |
| `0x00100c04` | `strrchr` | 1 Thumb runtime | Scans a byte string to its NUL remembering the last match of (char)c, NUL included |
| `0x00101434` | `isspace` | 1 Thumb runtime | Returns __rt_ctype_table()[c] & 1 (__ARM_CT_S) |
| `0x00101724` | `__vfscanf` | 1 Thumb runtime | scanf core: walks the format via callbacks, handles %, *, width, hh/h/l/ll/L/j/z/t, %n, %[ bitmap, and dispatches to the _scanf_* converters. |
| `0x00101f94` | `fwrite` | 1 Thumb game | (ptr,size,nmemb,FILE): copies size*nmemb bytes into the stream buffer with memcpy, falls back to __flsbuf per byte, returns nmemb. |
| `0x001026e4` | `__rw::__rw_throw_proc` | 1 data pointer | Default handler stored in the throw-proc pointer: prints Exception: %s. to stderr, or exception/unexpected/bad_alloc text by id, then aborts. |
| `0x0010319c` | `__cxa_vec_new2` | 1 Thumb runtime | Args (count, size, padding, ctor, dtor, alloc, dealloc); allocates count*size+padding, writes ARM cookie {size, count} at -8 and runs ctor per element. |
| `0x0010323e` | `__cxa_pure_virtual` | 77 data pointers | The pure virtual slots of the game's vtables hold its Thumb address, 0x10323F; armcc gives them this name. |
| `0x00103248` | `__cxa_vec_new` | 1 Thumb runtime | Forwards (count, size, padding, ctor, dtor) to __cxa_vec_new2 with default allocation and the delete function. |
| `0x002ff1d0` | `_printf_pre_padding` | 7 Thumb game, 1 Thumb runtime | Unless left-justify flag set, emits width count of '0' (zero-pad flag) or ' ' through the putc callback, counting output. |
| `0x002ff1fc` | `_printf_post_padding` | 7 Thumb game, 1 Thumb runtime | If left-justify flag set, emits width count spaces through the putc callback, counting output. |
| `0x002ff454` | `_printf_int_common` | 4 Thumb game | Takes reversed digit buffer, prefix and length: applies precision zero-fill, width padding, emits prefix then digits through the putc callback. |
| `0x002ff7b0` | `__printf` | 1 Thumb game, 1 Thumb runtime | printf core: flag table, width/precision with '*', h/hh/l/ll/L/j/z/t modifiers, uppercase flag, dispatches each conversion, returns character count. |
| `0x00300130` | `_sputc` | 1 Thumb game, 2 Thumb runtime | Stores char at *handle and increments the pointer; vsnprintf calls it with 0 to NUL-terminate. |
| `0x00302688` | `operator new` | 7 Thumb game | Turns size 0 into 1 and loops calling malloc, invoking the current new_handler (or a default) until allocation succeeds. |
| `0x003026b0` | `__rw::__rw_throw` | 5 Thumb game | Variadic (id, ...): ids up to 3 go straight to the throw-proc pointer, others build a formatted exception first; used with ids 3, 4, 8, 9, 10. |
| `0x00302888` | `__aeabi_vec_new_cookie` | 2 Thumb game | Reorders (element_size, count, ctor, dtor) into __cxa_vec_new(count, size, 8, ctor, dtor); 8 is the ARM cookie size. |
| `0x003028d8` | `__aeabi_vec_delete` | 10 ARM game, 4 Thumb game | Runs the cookie-reading array destructor 0x1002f8 (array, dtor), then frees the returned cookie pointer; called from 10 game sites. |
| `0x00302990` | `fprintf` | 1 Thumb runtime | Variadic (stream, fmt, ...) forwarding to the vfprintf worker 0x2ff1a8; used with stderr by __rw_throw_proc. |
| `0x00302e78` | `std::ctype<char>::ctype` | 2 Thumb game | Ctor (tab, del, refs): sets vtable, uses the classic mask table when tab is null, builds toupper/tolower maps from the upper(8)/lower(16) masks. |
| `0x00303484` | `__cxa_guard_acquire` | 745 ARM game, 1 ARM sdk, 2 Thumb game | Returns 1 and sets *guard=1 if the guard is 0, else 0 (single-threaded); brackets 733 ARM static inits and the library's own. |
| `0x00303cd4` | `std::max<unsigned int>` | 2 Thumb game | Returns a reference to the larger of two unsigned values; used in string capacity growth. |

### Internal: reached only from the library

| Address | Code bytes | Reached from | Role (probable name, not counted) |
|---|---|---|---|
| `0x00100402` | 38 | 1 Thumb runtime | `_printf_wchar_common`: Wide twin of _printf_char_common (0x2ff22a): builds the printf state with wide flag 1 and the 16-bit format fetcher at 0x1003f8, calls the core 0x2ff7b0 |
| `0x00100428` | 16 | 1 Thumb runtime | `_snputwc`: swprintf's output callback: stores a 16-bit char and advances the pointer only while it is below the end pointer; the name is a guess |
| `0x00100c26` | 2 | 1 Thumb runtime |  |
| `0x00100c28` | 330 | 1 Thumb runtime | `_scanf_longlong`: scanf integer conversion into a 64-bit accumulator (__aeabi_lmul by base), handles sign and 0x/0 prefixes, stores 64-bit result. |
| `0x00100d72` | 330 | 1 Thumb runtime | `_scanf_int`: Same shape as the 64-bit one but with a 32-bit accumulator; stores to char/short/int according to hh/h flags. |
| `0x00100ebc` | 232 | 1 Thumb runtime | `_scanf_string`: %s/%c/%[ conversion, narrow input to narrow output: skips spaces unless %c/%[, tests a 256-bit charset bitmap, stores bytes and NUL. |
| `0x00100fa4` | 12 | 1 Thumb runtime | __vfscanf's format-reading callback. |
| `0x00100fb0` | 36 | 1 Thumb runtime | `__vfscanf_char`: Installs the narrow format reader (0x100fa4) and isspace (0x101434) into the scanf state, clears wide mode, calls __vfscanf. |
| `0x00100fd4` | 32 | 1 Thumb runtime | `_sgetc`: sscanf's input callback: reads the next byte of the string source. |
| `0x00100ff4` | 36 | 1 Thumb runtime | `_sbackspace`: sscanf's push-back callback: steps the string source back one byte. |
| `0x00101220` | 208 | 1 Thumb runtime | `_scanf_wstring`: %ls/%l[ with wide input stores 16-bit chars |
| `0x00102568` | 368 | 1 Thumb runtime | `__rw::__rw_vfmtwhat`: Reads RWSTDERR (default rwstderr:1), opens the catalog via the messages facet, fetches message id and formats it with the va_list. |
| `0x00102b90` | 136 | 1 Thumb runtime | Rogue Wave exception what() formatter: catalog text or __rw_errors[id] (23 strings), formatted with args and appended to the existing what. |
| `0x00102c18` | 20 | 1 Thumb runtime | `__rw::__rw_exception::__rw_exception`: Runs the std::exception ctor, then sets a vtable whose what() returns the +4 string and clears that string pointer. |
| `0x00103190` | 12 | 1 Thumb runtime | `std::exception::exception`: Only stores a vtable pointer; called first by the Rogue Wave exception ctor. |
| `0x001033ae` | 14 | 1 Thumb runtime |  |
| `0x002ff1a8` | 40 | 2 Thumb runtime | `_printf_char_file`: Calls _printf_char_common with the fputc-style callback 0x1000a8, then returns -1 if ferror (0x1000a0) reports an error. |
| `0x003027d0` | 88 | 2 Thumb runtime | `__rw::__rw_vsnprintf`: Allocating vsnprintf: default 64-byte buffer, calls vsnprintf and grows/retries until the output fits. |

### Unknown

| Address | Code bytes | Reached from | Role (probable name, not counted) |
|---|---|---|---|
| `0x00100144` | 38 | 1 ARM game | `_printf_charcount`: %n: stores the count of characters written so far through the argument pointer; reached through an ARM veneer. |
| `0x001001a8` | 88 | 3 Thumb game | `_printf_longlong_hex`: Hex printf conversion of a 64-bit value using digit table "0123456789ABCDEF@0X", 0x/0X prefix for #, then the int-common routine; holds hex int/ll/%p entries |
| `0x00100200` | 28 | 1 ARM game, 3 data pointers | printf hex conversion of an int (from reading the code; exact RVCT name not pinned). |
| `0x0010021c` | 10 | 1 ARM game | printf hex conversion of a long long, sharing the hex digit loop. |
| `0x00100226` | 26 | 1 ARM game | printf hex conversion of a pointer; reached through an ARM veneer. |
| `0x00100260` | 68 | 1 ARM game, 1 Thumb game | `__ARM_exceptions_buffer_init`: Allocates a 0x88-byte emergency exception buffer with an in-use byte; adjacent entries allocate (size <= 128, returns buf+8) and free it |
| `0x001002a4` | 6 | 1 Thumb game | Default terminate handler that __cxa_get_globals stores at +8: calls abort. |
| `0x001002aa` | 78 | 1 Thumb game | `__cxa_get_globals`: Lazily allocates a 32-byte per-thread C++ EH globals block (terminate handler at +8 defaults to abort, emergency buffer at +28); std::terminate reads it |
| `0x001003c8` | 22 | 2 Thumb game | `_printf_cs_common`: Outputs a %c/%s string via the wide (0x10083c) or narrow (0x100438) string writer by the state's wide flag; entries 0x1003de (%c) and 0x1003ee (%s) |
| `0x001003de` | 16 | 1 ARM game | `_printf_char`: %c: emits one character with padding; reached through an ARM veneer. |
| `0x001003ee` | 20 | 1 ARM game | `_printf_string`: %s: emits a byte string limited by precision, with padding. |
| `0x00100438` | 82 | 1 Thumb game | `_printf_str`: Writes a byte string to the printf state: length limited by precision (flag 0x20), pre-padding, per-char output callback, post-padding |
| `0x001004a4` | 108 | 1 ARM game | `_printf_int_dec`: Decimal conversion: divides by 10 via __rt_udiv10, sign prefixes - + and space; reached through an ARM veneer. |
| `0x00100510` | 28 | 1 ARM game | `atoi`: Saves errno, calls strtol(s, NULL, 10), restores errno; atoi and atol are identical on ARM |
| `0x00100540` | 108 | 1 ARM game |  |
| `0x00100654` | 10 | none found |  |
| `0x001006dc` | 168 | 1 Thumb runtime | `_strtoul`: Unsigned conversion core: 0x/0X prefix, base auto-detect 8/10/16, 16-bit halves for overflow (errno 2, returns -1), sets endptr |
| `0x00100800` | 60 | 1 ARM game | `snprintf`: (buf, n, fmt, ...) forwarding to vsnprintf; called from game code. |
| `0x0010083c` | 144 | 1 Thumb game | `_printf_mbtowc`: In wide printf, a byte string is converted to wide with the locale mbrtowc step (0x2ff530), padded, and each wide char sent to the callback |
| `0x001008cc` | 88 | 1 Thumb game | `_printf_wstr`: Wide twin of _printf_str: 16-bit string limited by precision, pre-padding, output, post-padding |
| `0x0010092c` | 112 | 1 ARM game | 64-bit decimal conversion for printf, dividing with _ll_udiv10; reached through an ARM veneer. |
| `0x00100a3c` | 16 | 1 Thumb game, 1 Thumb runtime | `_snputc`: vsnprintf's output callback: stores the character only while the bounded end is not reached. |
| `0x00100a4c` | 188 | 1 Thumb game | `_printf_wctomb`: Prints a 16-bit wide string for %ls: converts each wchar via the locale wcrtomb helper, honours precision, pre/post padding, emits bytes through the putc callback. |
| `0x00100b10` | 22 | 2 Thumb game | `_printf_lcs_common`: Picks the wide or narrow %lc/%ls writer by a state flag; extra entries at 0x100b26 (%lc, stores wchar+NUL) and 0x100b36 (%ls, precision -1) branch into it. |
| `0x00100b26` | 16 | 1 ARM game | printf %lc entry (wide character), reached through an ARM veneer. |
| `0x00100b36` | 10 | 1 ARM game | printf %ls entry (wide string). |
| `0x00100b48` | 68 | 2 Thumb game | `_printf_longlong_oct`: Builds octal digits (&7 +'0') of a 64-bit value, '#' flag adds a '0' prefix, then calls _printf_int_common. |
| `0x00100b8c` | 24 | 1 ARM game | `_printf_int_oct`: Fetches an int from va_list, truncates with _printf_truncate_unsigned, calls the octal formatter; entry 0x100ba4 is the 64-bit va_arg variant (_printf_ll_oct). |
| `0x00100ba4` | 20 | 1 ARM game | printf octal conversion of a long long. |
| `0x00100bf8` | 12 | 1 Thumb runtime | Calls __rt_raise(12 = SIGPVFN, pure virtual function called, arg); reached from a tiny stub at 0x103240 that is likely __cxa_pure_virtual. |
| `0x00100c1c` | 10 | 1 Thumb game | Wide string copy: passes n*2 bytes to an ARM memcpy. |
| `0x00101018` | 288 | 1 Thumb runtime | `_scanf_mbtowc`: %ls/%l[ with narrow input: converts each byte via the locale mbrtowc helper and stores 16-bit wide chars plus terminator. |
| `0x00101138` | 232 | 1 Thumb runtime | `_scanf_wctomb`: %s/%[ with wide input: matches chars against a wide charset list, converts each via the wcrtomb helper and stores bytes. |
| `0x001012f0` | 316 | none found | `_initio`: Opens stdin, stdout and stderr through freopen at startup. |
| `0x0010142c` | 8 | 1 Thumb runtime | Two-instruction wrapper calling std::terminate; its only reference is as the fallback new-handler inside operator new at 0x302688. |
| `0x00101450` | 724 | 1 ARM game | `_printf_fp_hex_real`: %a formatter: hexadecimal floating point. |
| `0x00101abc` | 532 | 1 Thumb game | Converts a sign plus 0xFF-terminated decimal digit buffer and exponent to a double using _btod_etento and extended mul/div; sets errno ERANGE on overflow. |
| `0x00101cd0` | 708 | 1 ARM runtime | `_scanf_really_real`: scanf floating conversion: sign, inf/nan and hex sub-parsers, locale decimal point, digit/exponent collection, stores float or double. |
| `0x00102064` | 808 | 1 ARM game |  |
| `0x0010239c` | 360 | 1 ARM game |  |
| `0x00102504` | 32 | 1 Thumb game | `catgets`: Takes (catd, set, msg, default string), looks the catd up in the open-catalog table and returns the default string unchanged; a stub catgets. |
| `0x00102524` | 34 | 1 Thumb game | `catopen`: Stub catalog open: allocates and frees a byte then returns -1; its result is tested against -1 by __rw_cat_open. |
| `0x00102546` | 34 | 1 Thumb game | `std::allocator<char>::allocate`: Calls operator new and raises Rogue Wave error 3 (bad_alloc) on null; string rep allocator called with size+14. |
| `0x001026d8` | 8 | 1 Thumb game | `std::allocator<char>::deallocate`: Thin wrapper over operator delete; called by the string rep release with (rep, size+14, 0). |
| `0x001026e0` | 4 | 5 data pointers |  |
| `0x0010277c` | 56 | 1 Thumb game | Linear search of a small table of open catalog descriptors at 0x6b0a28; helper of the catopen/catgets stubs. |
| `0x001027b4` | 110 | 1 Thumb game | `__rw::__rw_cat_open`: Calls catopen, returns -1 on failure, else stores catd plus locale in a free slot of the catalog table (growing it) and returns the index. |
| `0x00102822` | 30 | 1 Thumb game | `__rw::__rw_get_locale`: Returns the locale stored with catalog index n in the catalog table, or locale::classic() when out of range. |
| `0x00102840` | 54 | 1 Thumb game | `__rw::__rw_get_message`: Given catalog index, set and message id, validates the slot and calls catgets; returns null when catgets returns its default. |
| `0x00102876` | 4 | 2 data pointers |  |
| `0x0010287a` | 6 | 1 data pointer |  |
| `0x00102880` | 56 | 1 Thumb game |  |
| `0x001028b8` | 10 | 1 Thumb game | Non-virtual wrapper calling virtual slot +28 of a codecvt facet; used as a boolean by the char filebuf code. |
| `0x001028c2` | 4 | 1 data pointer |  |
| `0x001028c6` | 14 | 1 data pointer |  |
| `0x001028d4` | 10 | 1 Thumb game | `std::codecvt<char, char, mbstate_t>::encoding`: Wrapper calling do_encoding (vtable +24); result used as bytes-per-char width in filebuf seek code. |
| `0x001028de` | 4 | 1 data pointer |  |
| `0x001028e2` | 10 | 1 Thumb game | `std::codecvt<wchar_t, char, mbstate_t>::encoding`: Same vtable +24 wrapper as 0x1028d4, used by the wchar_t filebuf code. |
| `0x001028ec` | 4 | 1 data pointer |  |
| `0x001028f0` | 46 | 1 data pointer |  |
| `0x0010291e` | 10 | 1 Thumb game |  |
| `0x00102928` | 12 | 1 Thumb game |  |
| `0x00102934` | 30 | 1 Thumb game |  |
| `0x00102952` | 12 | 1 Thumb game |  |
| `0x0010295e` | 30 | 1 Thumb game |  |
| `0x0010297c` | 200 | 1 Thumb game | ctype_byname mask-table builder: classic table for C or POSIX, else setlocale(LC_CTYPE) and convert C-library ctype bits to 256 masks. |
| `0x00102a44` | 320 | 1 Thumb game | `std::ctype_byname<char>::ctype_byname`: Builds a mask table via 0x10297c, runs the ctype<char> ctor, sets its own vtable and rebuilds the upper/lower tables. |
| `0x00102b84` | 12 | 1 data pointer |  |
| `0x00102c2c` | 28 | 1 data pointer |  |
| `0x00102c48` | 26 | 1 Thumb game | Default ctor of the 8-byte catalog-table element: catd = -1 plus a copy of locale::classic(); used when the table grows. |
| `0x00102c62` | 12 | 2 Thumb game |  |
| `0x00102c6e` | 282 | 2 data pointers |  |
| `0x00102d88` | 12 | 1 data pointer |  |
| `0x00102d94` | 8 | 1 data pointer |  |
| `0x00102d9c` | 8 | 1 data pointer |  |
| `0x00102da4` | 8 | 1 data pointer |  |
| `0x00102dac` | 8 | 1 data pointer |  |
| `0x00102db4` | 784 | 4 ARM game | ios_base::Init constructor (from reading the code). |
| `0x001030c4` | 176 | 4 ARM game | ios_base::Init destructor (from reading the code). |
| `0x00103174` | 12 | 1 data pointer |  |
| `0x00103180` | 16 | 1 Thumb game, 1 data pointer | Destructor that destroys a std::string member at +16; referenced from a facet vtable. |
| `0x001032bc` | 72 | 2 Thumb game |  |
| `0x00103304` | 156 | 1 Thumb game |  |
| `0x001033a0` | 14 | 1 Thumb game | Destructor that frees the data pointer at +0 of a vector-like holder; used for the locale implementation's facet array. |
| `0x001033bc` | 8 | 1 Thumb game | Returns &data[i] for a word array (data at +0); identical to 0x302cd0. |
| `0x001033c4` | 128 | 1 Thumb game | Resizes the catalog table: allocates new 8-byte elements, copy-constructs old ones, default-fills the rest, frees the old array. |
| `0x00103444` | 20 | 1 Thumb game |  |
| `0x00103458` | 10 | 1 Thumb game |  |
| `0x00103462` | 10 | 1 Thumb game |  |
| `0x0010346c` | 150 | 1 data pointer |  |
| `0x00103502` | 50 | 1 Thumb game | Rogue Wave string rep allocation with growth (n + n/2 + n/8, at least n+32), via _C_get_rep; returns the data pointer. |
| `0x00103534` | 380 | 1 Thumb game | `std::string::replace`: Rogue Wave basic_string replace(pos1, n1, s, slen, pos2, n2); raises error 9 out_of_range and 8 length_error, reallocates or memmoves in place. |
| `0x001036b0` | 80 | 1 Thumb game | `std::string::operator=`: assign(const char*): strlen then replace, or clears/unshares for an empty string; image range also spans filebuf code. |
| `0x00103700` | 294 | 1 data pointer |  |
| `0x00103826` | 110 | 1 Thumb game, 1 data pointer |  |
| `0x00103894` | 376 | 1 data pointer |  |
| `0x00103a0c` | 302 | 1 data pointer |  |
| `0x00103b3a` | 110 | 1 Thumb game, 1 data pointer |  |
| `0x00103ba8` | 380 | 1 data pointer |  |
| `0x00103d24` | 22 | 1 Thumb game |  |
| `0x00103d3a` | 18 | 1 Thumb game |  |
| `0x00103d4c` | 18 | 1 Thumb game |  |
| `0x00103d5e` | 42 | 1 Thumb game |  |
| `0x00103d88` | 2 | 1 data pointer |  |
| `0x00103d8a` | 6 | 1 data pointer |  |
| `0x00103d90` | 22 | 1 Thumb game |  |
| `0x00103da6` | 18 | 1 Thumb game |  |
| `0x00103db8` | 18 | 1 Thumb game |  |
| `0x00103dca` | 44 | 1 Thumb game |  |
| `0x00103df6` | 2 | 1 data pointer |  |
| `0x00103df8` | 6 | 1 data pointer |  |
| `0x00103dfe` | 10 | 1 Thumb game |  |
| `0x002ff22a` | 38 | 1 Thumb game, 3 Thumb runtime | `_printf_char_common`: Builds the __printf state (putc callback, handle, narrow format reader 0x2ff220) and calls __printf; shared by sprintf, vsnprintf and file printf. |
| `0x002ff264` | 496 | 2 Thumb runtime | `__flsbuf`: Writes one char to a FILE when its buffer is full or unbuffered: allocates the buffer, handles line buffering on newline, flushes via _writebuf. |
| `0x002ff504` | 22 | 1 Thumb game | `_printf_truncate_signed`: Sign-extends the value to 8 or 16 bits according to the hh / h printf flags. |
| `0x002ff51a` | 22 | 3 Thumb game | `_printf_truncate_unsigned`: Zero-extends the value to 8 or 16 bits according to the hh / h printf flags. |
| `0x002ff530` | 64 | 2 Thumb game, 1 Thumb runtime | Single byte to wide char: uses the locale ctype table, or calls the locale's own mbrtowc hook when the multibyte flag is set; returns 1 or -1. |
| `0x002ff5f8` | 20 | 3 Thumb game | `_seterr`: Marks a FILE as errored: sets the error flag bit 0x80, clears a mode bit and zeroes the buffer count and pointer. |
| `0x002ff60c` | 76 | 2 Thumb game, 1 Thumb runtime | `_writebuf`: Writes a FILE buffer to the device: optional seek first (0x15b4b4), then the write call (0x15b4bc); on failure marks the stream errored. |
| `0x002ff658` | 76 | 2 Thumb game | `_fflush`: Flushes pending output of a FILE through _writebuf and resets the buffer pointers; used by fclose and the read/write switch. |
| `0x002ff6a4` | 68 | 1 Thumb game | `_deferredlazyseek`: Clears a pending-seek flag, flushes and resyncs the buffer position when the saved position differs; called from __flsbuf. |
| `0x0030000c` | 16 | 1 Thumb game, 1 Thumb runtime | `_is_digit`: Returns 1 if c-'0' < 10 else 0; used by __printf and scanf float parsing. |
| `0x00300048` | 68 | 3 Thumb game | Wide char to single byte: uses the locale ctype table for c<256, or calls the locale's own wcrtomb hook when multibyte; returns 1 or -1. |
| `0x0030013a` | 30 | 2 Thumb game, 2 Thumb runtime | `_chval`: Digit value of a character (0-9, A-Z/a-z as 10+) returning -1 if not below the base; used by the scanf integer converters. |
| `0x00300364` | 208 | 2 Thumb game | `_btod_etento`: Computes 10^n in extended (12-byte) precision from tables, splitting n by 55, multiplying via _btod_emul and dividing for negative n. |
| `0x0030056c` | 136 | 2 Thumb game | `_printf_fp_infnan`: Prints INF/inf/NAN/nan (uppercase by flag) with optional sign char and width padding; used by the %e/%f/%g and %a formatters. |
| `0x003007aa` | 406 | 1 Thumb game | `_fp_digits`: Generates up to 17 decimal digits of a double plus decimal exponent using _btod_etento and extended mul/div |
| `0x00300940` | 632 | 1 ARM game | `_printf_fp_dec_real`: %e/%f/%g formatter built on the digit generator 0x3007aa. |
| `0x00301ef0` | 32 | 1 Thumb game, 1 Thumb runtime | Searches a list of 16-bit chars for a wide char, with negate flag (wide %[ set test) |
| `0x00301f10` | 148 | 2 Thumb game | `freopen`: (name, mode, stream): parses the mode, closes and reopens the stream. |
| `0x00301fa4` | 84 | none found | `fopen`: Finds or allocates an 84-byte FILE with malloc and calls freopen on it. |
| `0x00301ff8` | 12 | 1 Thumb game |  |
| `0x00302004` | 76 | 1 Thumb game | `setvbuf`: Sets a stream's buffer and buffering mode. |
| `0x00302050` | 80 | 2 Thumb game | `fclose`: Flushes and closes a stream, freeing its buffer. |
| `0x003020a8` | 28 | 1 ARM game, 1 Thumb game, 1 Thumb runtime | `std::terminate`: Gets the EH globals (0x1002aa), calls a one-shot handler at +16 (cleared first) or the terminate handler at +8, then abort. |
| `0x003023b8` | 244 | 2 Thumb game |  |
| `0x003024ac` | 158 | 2 Thumb game | Builds the locale name string for a category mask: the single category's name, or '*' plus 5x8 hex words of the __rt_locale pointers. |
| `0x0030254a` | 106 | 1 Thumb game | `_setlocale_r`: (buffer, category mask 1..31, name): NULL name queries; a '*' name decodes the hex encoding back into __rt_locale; otherwise applies the named locale. |
| `0x003025b4` | 156 | 1 Thumb game | Applies a named locale per category bit, calling _get_lc_ctype/_get_lc_numeric (others linked out as nops) into __rt_locale, then builds the result name. |
| `0x00302678` | 16 | 2 Thumb game | `std::string::string`: Default ctor: stores the shared null-rep data pointer (0x7cb2cc) into the string. |
| `0x00302710` | 8 | 6 Thumb game, 5 Thumb runtime | `operator new[]`: Just calls operator new; used as the default array allocator and by many library allocations. |
| `0x00302718` | 56 | 2 Thumb game, 1 Thumb runtime | `std::string::string`: Construct from C string: strlen, allocate rep, memcpy; null-rep when empty. Overload (const char*, const allocator&). |
| `0x00302750` | 60 | 1 Thumb game, 1 Thumb runtime | `std::string::string`: Copy ctor: shares the rep by bumping its refcount, or deep-copies when the rep is unshareable (refcount -1). |
| `0x0030278c` | 12 | 5 Thumb game, 1 Thumb runtime | `std::string::~string`: Calls the rep unlink (refcount drop and free); used as the element destructor in __aeabi_vec_new_cookie calls. |
| `0x00302798` | 36 | 3 Thumb game, 1 Thumb runtime | `std::locale::locale`: Default ctor: copies the global locale implementation pointer (initialising it first if null) and increments its refcount at +28. |
| `0x003027bc` | 20 | 1 Thumb game, 1 Thumb runtime | Destroys the locale implementation's string-name array via __aeabi_vec_delete with the string destructor. |
| `0x0030289c` | 60 | 1 Thumb game | `std::string::operator=`: Assignment from another string: shares the rep (refcount++) after unlinking, or copies via replace when the rep is unshareable. |
| `0x003028e4` | 20 | 2 Thumb game | `setlocale`: setlocale(category, name) wrapper forwarding to the C library worker with its locale state block. |
| `0x003029a6` | 58 | 4 Thumb game | `__rw::__rw_setlocale::__rw_setlocale`: RAII: saves a copy of the current setlocale(cat, 0) name, then sets the requested locale name for category cat. |
| `0x003029e0` | 64 | 3 Thumb game | Guarded static {ptr, size} catalog table with atexit dtor; returns its address (Rogue Wave messages catalog list). |
| `0x00302a20` | 26 | 4 Thumb game | `__rw::__rw_setlocale::~__rw_setlocale`: Restores the saved locale name with setlocale and frees the saved copy. |
| `0x00302a3a` | 54 | 2 Thumb game | `std::locale::operator=`: Copies the implementation pointer: increments the new refcount at +28, drops the old one and deletes it when it reaches zero. |
| `0x00302a70` | 72 | 2 Thumb game | `std::locale::classic`: Returns a guarded static locale built from the classic implementation (initialising locales first), registered with atexit. |
| `0x00302ab8` | 264 | 2 Thumb game | Locale facet lookup by id (use_facet helper): checks the facet array, falls back to a factory, raises error 4 (bad_cast) if missing. |
| `0x00302bc0` | 72 | 2 Thumb game | Resizes a facet-pointer vector: new[] array, copies old entries, fills the rest with a value, frees the old array. |
| `0x00302c08` | 36 | 2 Thumb game | `std::locale::locale`: Constructs a locale from an implementation pointer: ensures locale init, stores it and increments its refcount. |
| `0x00302c2c` | 128 | 1 Thumb game | Installs a facet into a locale implementation: assigns the facet id from a global counter, grows the array, releases the old facet. |
| `0x00302cac` | 36 | 6 Thumb game | `std::locale::~locale`: Decrements the implementation refcount at +28 and destroys/deletes the implementation when it reaches zero. |
| `0x00302cd0` | 8 | 1 Thumb game | Returns &data[i] for a word array; identical to 0x1033bc. |
| `0x003031a4` | 16 | 2 Thumb game, 1 Thumb runtime | `std::ctype<char>::is`: Returns (table[c] & mask) != 0 using the 16-bit mask table at +20 |
| `0x003031b4` | 40 | 2 Thumb game, 1 data pointer |  |
| `0x003031dc` | 12 | 3 Thumb game | `std::locale::locale`: Copy ctor: copies the implementation pointer and increments its refcount at +28. |
| `0x003032e4` | 20 | 1 Thumb game |  |
| `0x003032f8` | 232 | 1 Thumb game | Locale implementation ctor: facet array of n slots, a 6-entry string-name array (vec_new_cookie), copied locale name, refcount. |
| `0x003033e0` | 28 | 3 Thumb game | Locale implementation dtor: frees the name, the facet array and the category-name strings. |
| `0x003033fc` | 136 | 3 Thumb game | One-time locale init: builds the classic (C) implementation with category names and a second one, and sets the global locale pointer. |
| `0x00303664` | 124 | 1 Thumb game |  |
| `0x003036e0` | 16 | 2 Thumb game |  |
| `0x003036f0` | 96 | 2 Thumb game |  |
| `0x00303750` | 52 | 1 Thumb game |  |
| `0x00303784` | 124 | 1 Thumb game |  |
| `0x00303800` | 16 | 2 Thumb game |  |
| `0x00303810` | 96 | 2 Thumb game |  |
| `0x00303870` | 52 | 1 Thumb game |  |
| `0x00303ac8` | 136 | 1 Thumb game |  |
| `0x00303b80` | 20 | 1 Thumb game | Copy ctor of the 8-byte catalog-table element (catd, locale): copies catd and assigns the locale. |
| `0x00303c48` | 10 | 2 Thumb game |  |
| `0x00303c52` | 14 | 1 Thumb game |  |
| `0x00303ce0` | 128 | 3 Thumb game | `std::string::_C_get_rep`: Allocates a refcounted string rep (12-byte header {refs, capacity, size}) for (capacity, size); raises error 8 length_error if too large. |
| `0x00303f38` | 12 | 3 Thumb game | `std::char_traits<char>::copy`: Calls memcpy and returns the destination; used by string construct/replace. |
| `0x00303f44` | 72 | 4 Thumb game | `std::string::_C_unlink`: Unless it is the null rep, decrements the rep refcount at data-12 and frees the rep (size+14) via deallocate when it drops to zero. |
| `0x00303f8c` | 20 | 2 Thumb game | String rep add-reference: increments the refcount unless the rep is the shared null rep. |
| `0x00303fa0` | 24 | 2 Thumb game | `std::string::replace`: Overload forwarding (pos, n1, s, n) to the 6-argument replace 0x103534 |
| `0x00303fb8` | 28 | 2 Thumb game |  |
| `0x00303fd4` | 10 | 6 Thumb game |  |
| `0x00303fde` | 22 | 2 Thumb game |  |
| `0x00303ff4` | 28 | 2 Thumb game |  |
| `0x00304010` | 20 | 4 Thumb game |  |
| `0x0030445c` | 24 | 2 Thumb game |  |
| `0x00304474` | 28 | 2 Thumb game | `std::fpos<mbstate_t>::operator+`: Copies the position, adds a streamoff to its offset and copies the result out; called from filebuf seek code. |
| `0x00304490` | 30 | 2 Thumb game |  |
| `0x003044ae` | 16 | 2 Thumb game |  |
| `0x003044be` | 32 | 2 Thumb game |  |
| `0x003044de` | 26 | 2 Thumb game |  |
| `0x003044f8` | 68 | 2 Thumb game |  |
| `0x0030453c` | 20 | 2 Thumb game |  |
| `0x00304550` | 28 | 2 Thumb game |  |
| `0x0030456c` | 24 | 2 Thumb game |  |
| `0x00304584` | 30 | 2 Thumb game |  |
| `0x003045a2` | 42 | 4 Thumb game |  |
| `0x00304674` | 36 | 2 Thumb game |  |

<!-- end of generated section -->
