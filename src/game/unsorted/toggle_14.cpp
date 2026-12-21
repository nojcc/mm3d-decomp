/* FUN_00156ab0 (0x156AB0) flips an object's index at +0x14 between 0 and 1 when the byte at +0x18 is set, and
 * FUN_0015aa4c (0x15AA4C) returns the current one of its two buffers at +4 plus an offset; its class has no header
 * (0x1419EC calls both). Written from the game's code: no zeldaret counterpart. */
#include "global.h"

typedef struct Unk156AB0 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u8* unk_04[2];
    /* 0x0C */ char unk_0C[0x8];
    /* 0x14 */ s32 unk_14; // 0 or 1
    /* 0x18 */ u8 unk_18;
} Unk156AB0;

extern "C" {

void FUN_00156ab0(Unk156AB0* self) {
    if (self->unk_18) {
        self->unk_14 = 1 - self->unk_14;
    }
}

u8* FUN_0015aa4c(Unk156AB0* self, s32 offset) {
    return self->unk_04[self->unk_14] + offset;
}
}
