/* armcc 5.04 b82 matched TU. */
/* FUN_005f28c4 (0x5F28C4): shows a frame of the animation at +0x288, or none for a negative one. FUN_005f0920
 * (0x5F0920): shows the frame after the given one of the animation at +0x2A4, or none for a negative one. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk5F28C4 {
    /* 0x000 */ char unk_000[0x234];
    /* 0x234 */ UiAnimPlayer* player;
    /* 0x238 */ char unk_238[0x50];
    /* 0x288 */ UiAnim* anim;
} Unk5F28C4;

typedef struct Unk5F0920 {
    /* 0x000 */ char unk_000[0x248];
    /* 0x248 */ UiAnimPlayer* player;
    /* 0x24C */ char unk_24C[0x58];
    /* 0x2A4 */ UiAnim* anim;
} Unk5F0920;

extern "C" {

void FUN_005f28c4(Unk5F28C4* self, s32 frame) {
    if (frame >= 0) {
        UiAnimPlayer_SetAnim(self->player, self->anim);
        UiAnimPlayer_SetFrame(self->player, frame);
    } else {
        UiAnimPlayer_SetAnim(self->player, NULL);
    }
}

void FUN_005f0920(Unk5F0920* self, s32 frame) {
    if (frame >= 0) {
        UiAnimPlayer_SetAnim(self->player, self->anim);
        UiAnimPlayer_SetFrame(self->player, frame + 1);
    } else {
        UiAnimPlayer_SetAnim(self->player, NULL);
    }
}
}
