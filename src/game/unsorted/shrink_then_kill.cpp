/* armcc 5.04 b82 matched TU. */
/* FUN_00385a30 (0x385A30): shrinks by three a frame with a sound, and removes itself after 90 frames. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk385A30 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x14];
    /* 0x20C */ s16 timer;
    /* 0x20E */ char unk_20E[0xE];
    /* 0x21C */ s16 alpha;
} Unk385A30;

extern "C" {

void FUN_00385a30(Actor* thisx, PlayState* play) {
    Unk385A30* self = (Unk385A30*)thisx;

    self->timer++;
    if (self->timer <= 90) {
        self->alpha = self->alpha > 3 ? self->alpha - 3 : 0;
        Actor_PlaySfx_FlaggedCentered2(thisx, 0x10002F3);
    } else {
        Actor_Kill(thisx);
    }
}
}
