# Grezzo's classes: code with no zeldaret counterpart

Most of what is matched so far was ported from zeldaret/mm's C. Much of the rest of the game is Grezzo's own
C++: the 3DS-side model, animation, layout and resource code, with no N64 counterpart and often nothing in
zeldaret/oot3d either. This page is how to work on that code, with `AnimPlayer` (the material-animation
player, `include/z3Dactor.h`) as the worked example.

The rules don't change: natural C++ only, names only with evidence (CONTRIBUTING section 6), and every
claim marked as read, inferred or not known.

## 1. Find the class through its vtable

A Grezzo class with virtual functions keeps a vtable pointer at +0x00, and its constructor stores the vtable's
address point there. The build uses `--no_rtti`, so a vtable is two header words (offset-to-top, then 0 where
the type info would be) followed by one word per slot, each a function address or 0.

1. **Find a store of the address point.** A constructor or destructor loads a literal-pool word pointing into
   `.constdata` and stores it at `[r0]`. That word is the address point; the header is the two words before it.
2. **Read the slots** from the address point until a word is neither a code address nor 0. Two zero words
   followed by a word that another constructor stores mark the next vtable's header.

   ```python
   import struct

   code = open("orig/us/code.bin", "rb").read()


   def word(a):
       return struct.unpack_from("<I", code, a - 0x100000)[0]


   point = 0x63BF20
   for i in range(24):
       print(i, hex(point + 4 * i), hex(word(point + 4 * i)))
   ```

3. **Check each slot's size** in `config/us/functions.csv` (the `code` column), whether it is matched
   (`config/us/matched.csv`), and its category in `config/us/progress_categories.csv` (`sdk` and `runtime`
   functions are out of scope).
4. **Look for a base class.** A slot whose function also sits in another vtable, or a second vtable pointer
   stored at a nonzero offset, means inheritance. Without either, treat the class as standalone.
5. **Find the callers.** A direct `bl` names the function; a virtual call loads the vtable from `[rN]` and
   calls `[vtable, #slot*4]`. Matched callers that call through a slot tell you that slot's arguments.

A 0 slot is a virtual function armlink removed because nothing called it (`--vfe`). Declare it anyway, with a
`vfunc_<offset>` name, so the slots after it keep their offsets.

## 2. Recover the members from field accesses

- **Setters and getters** are the cheapest evidence. An 8-byte `str`/`strb`/`vstr` then `bx lr` gives a field's
  offset and width; a getter's load gives its signedness (`ldrsb` is a plain `char` under `--signed_chars`,
  `ldrb` an unsigned byte).
- **The constructor** writes every field's initial value, in order, so it gives the class's size and a default for
  each field. The destructor shows which fields own something (it walks them and releases each).
- **The bigger methods** give the fields' meaning: what a loop runs over, which field is a count, which is a
  flag tested before a step.
- **Runtime watches** settle what static reading can't. `docs/frame.md` ("Material animations") found
  `AnimPlayer` by scanning memory for a float that steps by the word after it each tick, then watching it.

Name a field only from what its accesses show. Otherwise use `unk_<offset>`.

## 3. Declare it

- Declare the class once, in the header that owns its subsystem, with every slot in vtable order and a comment
  giving each slot's index and address. Give fields `/* 0x.. */` offsets and end with the size.
- **The key function decides where the vtable is emitted.** armcc emits a class's vtable only in the file that
  defines its first virtual function that is not inline (the key function), usually the destructor in slot 0.
  Until a file defines that function, no file emits the vtable, so methods can be placed without placing it.
- **Placing the vtable.** Define the key function, name `_ZTV<class>` in `symbols/data.csv` with no unit (at
  the two header words), and give every slot's function a `symbols/functions.csv` row with its mangled name.
  A slot that is 0 in the game is a virtual armlink removed with `--vfe`: declare it in its place (as
  `vfunc_<offset>`) and list its mangled name in `symbols/vtable_zeros.csv`, which the build resolves to 0
  (`docs/build_pipeline.md`, "Shared statics and static constructors").
- **Deleting destructors.** A virtual destructor makes armcc emit a deleting destructor (`D0`) for slot 1 as well.
  When slot 1 is 0 in the game, list `_ZN<class>D0Ev` in `symbols/vtable_zeros.csv`: the build discards it.
- **Derived classes.** A class whose destructor ends in a tail call to another destructor derives from that one's
  class, and inherits the slots it doesn't override (same address in both vtables). Declare the base, derive from
  it, and override only the slots whose address differs; a slot the base fills but the derived class has as 0 is
  an override --vfe removed. The classes at 0x63C138 to 0x63C288 derive from the one at 0x63C814, which derives
  from the one at 0x63AB30 (`include/grezzo/`).
- Put the methods in one file, the class's own (`src/game/anim_player.cpp` for `AnimPlayer`). The build places
  each function by its symbol's address, so a file's functions needn't be next to each other in the image.
  Without an assert string naming the source file, the file name is a placeholder, and says so.
- **A family of small sibling classes may share one file** when they share a base and a role and each has only a
  method or two: `src/game/grezzo/message_elements.cpp` and `include/grezzo/message_elements.h` hold the message
  elements, one class per control code, all deriving from `UnkMessageElement`. Name the file after the family's
  role, say in its header comment which classes it holds and why the name is a placeholder, and keep each class
  declared once. A class that grows past a few methods, or turns out to have its own source file, moves to a file
  of its own.
- **A class with no known source file or name** goes in `src/game/grezzo/class_<vtable>.cpp`, with its
  declaration in `include/grezzo/class_<vtable>.h`. `<vtable>` is the vtable's address point (the word the
  constructor stores, slot 0) as 8 lowercase hex digits, as in `FUN_` names: `class_0063c030.cpp`. When evidence
  for the real name turns up (section 4), rename both files and the class. An assert string names only the file:
  the class at 0x63AB4C is in `package.cpp`, from the game's `Package.cpp`, and is still `Unk63AB4C`.
- Each method's `symbols/functions.csv` row needs the `mangled` column (armcc's symbol, for example
  `_ZN10AnimPlayer6UpdateEv`): the build places a C++ function by that name.

## 4. What counts as evidence for a name

A method's name is a claim like any other (CONTRIBUTING section 6, rule 1). For Grezzo's code these count:

- **Runtime behaviour**, recorded in a doc: a watch, a probe, or a memory scan that shows what the function does
  in the running game.
- **A matched caller** that calls it directly, or a slot that matched code calls with arguments that fix its role.
- **An assert string** naming its source file (`docs/source_file_attribution.md`).
- **A placed data table** holding its address: once a C file places the vtable, each slot's function is named by
  the table.

The `names` check (`tools/checks/name_evidence.py`) enforces this mechanically for code shapes that many
functions share. An 8-byte setter has dozens of byte-identical twins in the game, so it needs a placed caller,
table or assert string. Until then it is `FUN_<address>`, with the intended name in the `candidate` column of
`symbols/functions.csv` and the reason in `candidate_evidence`. What a field access suggests about a role goes
in a comment, not in the name.

## Worked example: AnimPlayer

**zeldaret/oot3d first.** oot3d has no `AnimPlayer` and no class with this vtable. Its nearest relative is
`SkeletonAnimationModel_unk_0C` (`include/graphics/skeleton_animation_model.hpp`, at a skeleton model's +0xC),
a material-animation player with inline `SetAnimSpeed` and `SetAnimType`. It has no vtable and a different
layout (frame at +0x8, speed at +0xC), so it gives no names or offsets for this class. Nothing there names
the empty function `Step` calls (below).

**The vtable** (read from `orig/us/code.bin`). The address point is 0x63BF20; the header is 0x63BF18; the last
slot is 0x63BF70. There are 21 slots, and three of them (5, 18 and 20) are 0. Every slot belongs to `AnimPlayer`
itself, with no base class visible. The constructor is 0x1F203C, which stores the address point.

| Slot | Function | Code | What it is | Evidence |
|---|---|---|---|---|
| 0, 1 | 0x1EE430, 0x5EC464 | 96, 100 | the complete and deleting destructors | both store the vtable and hand each of `targets` to the object at 0x6A3A48 (`AnimTargetMgr`); the deleting one then calls operator delete (0x300234) |
| 2 | 0x5EC308 | 248 | `Step` | runtime watches (`docs/frame.md`); `Update` calls it through +8 |
| 3 | 0x223F8C | 144 | `Update` | runtime watches (`docs/frame.md`); matched `AnimPlayerList::Update` calls it |
| 4 | 0x229B94 | 516 | `SetAnim` | sets `anim`, the frame to 0 and `done` to false; matched En_Syateki_Okuta calls it with an animation |
| 6–11 | 0x5EC410, 0x5EC400, 0x5EC450, 0x5EC444, 0x5EC458, 0x5EC408 | 8–12 | `SetModel`, `SetSpeed`, `SetLoop`, `Pause`, `Resume`, `SetGroup` | field accesses; the names stood as `candidate` (ambiguous shapes, section 4) until the placed vtable gave each one a data-table slot |
| 12–19 | 0x610A44 to 0x6109BC | 8–196 | getters for `group`, `frame`, `done` and `anim`; the group test; a frame setter | disassembly; the getters and the group test are placed as `FUN_<address>` in `anim_player_2.cpp` and `anim_player_3.cpp` (other files, so the vtable is no evidence for their names) |

**The fields** come from those methods. `Step` adds `speed` (+0x14) to `frame` (+0x10), and wraps it at the
animation's frame count when `loop` (+0x18) is set. It does nothing while `paused` (+0x19) is set, or while
slot 13 says the player's `group` (+0x1C) is held. `Update` steps the player when `autoStep` (+0x1B) is set,
then calls slot 2 of each of `targetCount` (+0xA0) entries of `targets` (+0x20) with `model` (+0x8) and the
frame. That is why `targets` are `AnimTarget*`, a class of their own.

**Placed:** the destructors, `Update` and the six setters (`src/game/anim_player.cpp`), and with the
destructor the vtable itself at 0x63BF18. Its slots 5, 18 and 20 are in `symbols/vtable_zeros.csv`. Not placed:

- **`Step`.** A draft matches only once linked. Where the draft's object calls an empty destructor (of the
  value the frame-count helper returns, as the draft writes it), the game has a NOP: armlink inlined every call
  to that `bx lr` function, so no call is left to say which function it was. `compile.py` reproduces the NOP only
  for a call to a named `bx lr` function, and naming one without evidence would break the naming rule.
- **`SetAnim` and slots 15 and 16** (0x22401C, 0x6109CC), which haven't been tried.

**A name clash, fixed.** Three functions named `AnimPlayer_*` belonged to the UI layout's own animation player:
they store bytes at +8, +9 and +0xA, where this class keeps a pointer and its loop flag, and call 0x192984
directly. They are now `UiAnimPlayer_Play`, `UiAnimPlayer_SetFrame` and `UiAnimPlayer_SetAnim` (`docs/ui.md`).

## Using m2c as a reading aid

The 3DS armcc fork of m2c (`-t ctr`, github.com/ShiromiyaG/m2c, branch `armcc`) drafts readable C from a
function's disassembly. In a trial outside the repo, on AnimPlayer and eight matched controls, its types, float handling and calling convention were right when it was
given the callees' prototypes. Without them it dropped arguments that a function only passes through. Use its
output to read a function, then write the C++ by hand under the rules. Never paste it in.
