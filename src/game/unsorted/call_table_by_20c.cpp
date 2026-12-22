/* armcc 5.04 b82 matched TU. */
/* FUN_004f9aa8 (0x4F9AA8): calls the function the table at 0x679580 holds for the byte at +0x20C, when there is one.
 * FUN_0050938c (0x50938C): calls the function the table at 0x6795A8 holds for the byte at +0x20C, when there is one.
 * Written from the game's code. */
#include "global.h"

typedef void (*Unk4F9AA8Func)(void* self, PlayState* play);

typedef struct Unk4F9AA8 {
    /* 0x0 */ char unk_0[0x20C];
    /* 0x20C */ u8 unk_20C;
} Unk4F9AA8;

extern "C" {

extern Unk4F9AA8Func D_00679580[];

void FUN_004f9aa8(Unk4F9AA8* self, PlayState* play) {
    if (D_00679580[self->unk_20C] != NULL) {
        D_00679580[self->unk_20C](self, play);
    }
}

extern Unk4F9AA8Func D_006795A8[];

void FUN_0050938c(Unk4F9AA8* self, PlayState* play) {
    if (D_006795A8[self->unk_20C] != NULL) {
        D_006795A8[self->unk_20C](self, play);
    }
}
}
