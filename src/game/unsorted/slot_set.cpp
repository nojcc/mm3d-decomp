/* armcc 5.04 b82 matched TU. */
/* FUN_00194bb4 stores the word Unk194BB4Src_GetUnk4C reads from `src` in slot `index` of the table at +0x1D0; called
 * from 0x15A3F0, 0x18B528 and 0x18FDA8. The getter lives in src/game/unsorted/slot_source.cpp: the game keeps the
 * call's frame and argument move, with the getter's load in place of the BL (armlink's --inline). Written from the
 * game's code; no assert string names the file. */
#include "slot_source.h"

struct Unk194BB4 {
    /* 0x000 */ char unk_000[0x1D0];
    /* 0x1D0 */ void* slots[1];
};

extern "C" void FUN_00194bb4(Unk194BB4* self, s32 index, Unk194BB4Src* src) {
    self->slots[index] = Unk194BB4Src_GetUnk4C(src);
}
