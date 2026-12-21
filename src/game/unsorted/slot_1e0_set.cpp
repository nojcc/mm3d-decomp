/* FUN_0014615c (0x14615C): whether pointer index of the array at +0x1E0 of an object whose class has no header is
 * set (0x132408 and 0x5E5DA4 call it). Written from the game's code: no zeldaret counterpart. */
#include "global.h"

typedef struct Unk14615C {
    /* 0x000 */ char unk_000[0x1E0];
    /* 0x1E0 */ void* unk_1E0[5]; // the count is a guess from its caller's loop
} Unk14615C;

extern "C" bool FUN_0014615c(Unk14615C* self, s32 index) {
    return self->unk_1E0[index] != NULL;
}
