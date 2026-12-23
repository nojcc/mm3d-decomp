/* armcc 5.04 b82 matched TU. */
/* FUN_00353230 (0x353230): as mm's pictograph checks: marks the actor when it is in the picture, and returns the
 * result. Written from the game's code. */
#include "global.h"

typedef struct Unk353230 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xC06];
    /* 0xDFE */ s16 unk_DFE;
    /* 0xE00 */ char unk_E00[0xA];
    /* 0xE0A */ s16 unk_E0A;
} Unk353230;

extern "C" {

s32 FUN_00353230(PlayState* play, Actor* thisx) {
    Unk353230* self = (Unk353230*)thisx;
    s32 ret = Snap_ValidatePictograph(play, thisx, 8, &thisx->focus.pos, &thisx->shape.rot, 10.0f, 400.0f, 0x4000);

    if (ret == 0) {
        self->unk_DFE = 1;
        self->unk_E0A = 3;
    }
    return ret;
}
}
