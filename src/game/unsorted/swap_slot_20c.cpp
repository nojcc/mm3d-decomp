/* armcc 5.04 b82 matched TU. */
/* FUN_00613fe0 (0x613FE0): swaps its third argument into slot N of the words at +4 of the object at +0x20C and returns
 * the old one, or returns 0 when there is no object. Written from the game's code. */
#include "global.h"

typedef struct Unk613FE0Obj {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 slots[1];
} Unk613FE0Obj;

typedef struct Unk613FE0 {
    /* 0x0 */ char unk_0[0x20C];
    /* 0x20C */ Unk613FE0Obj* unk_20C;
} Unk613FE0;

extern "C" {

u32 FUN_00613fe0(Unk613FE0* self, s32 index, u32 value) {
    u32 old;

    if (self->unk_20C == NULL) {
        return 0;
    }
    old = self->unk_20C->slots[index];
    self->unk_20C->slots[index] = value;
    return old;
}
}
