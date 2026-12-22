/* armcc 5.04 b82 matched TU. */
/* FUN_001c40cc (0x1C40CC): moves one of its two values on by some, while it is on. Written from the game's code. */
#include "global.h"

typedef struct Unk1C40CC {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ char unk_0D[0x5F];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ f32 unk_70;
} Unk1C40CC;

extern "C" {

void FUN_001c40cc(Unk1C40CC* self, s32 which, s32 amount) {
    if (self->unk_0C != 0) {
        switch (which) {
            case 0:
                self->unk_6C += amount;
                break;
            case 1:
                self->unk_70 += amount;
                break;
        }
    }
}
}
