/* armcc 5.04 b82 matched TU. */
/* FUN_0020ac4c (0x20AC4C): fills the first empty slot of four and returns whether there was one. Five functions call
 * it. Written from the game's code: no zeldaret counterpart. No assert string names the file, so the name is a
 * placeholder. */
#include "global.h"

// One of the four slots FUN_0020ac4c fills. Its owner is not known.
struct Unk20AC4C {
    /* 0x0 */ void* unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ f32 unk_8;
    /* 0xC */ u32 unk_C;
};

extern "C" {

bool FUN_0020ac4c(Unk20AC4C* slots, void* arg0, u32 arg1, f32 arg2, u32 arg3) {
    for (s32 i = 0; i < 4; i++, slots++) {
        if (slots->unk_0 == NULL) {
            slots->unk_0 = arg0;
            slots->unk_4 = arg1;
            slots->unk_8 = arg2;
            slots->unk_C = arg3;
            return true;
        }
    }
    return false;
}
}
