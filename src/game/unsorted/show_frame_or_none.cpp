/* armcc 5.04 b82 matched TU. */
/* FUN_001c1118 (0x1C1118): shows a frame of the animation at +0x28C, or none for a negative one. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk1C1118 {
    /* 0x000 */ char unk_000[0x238];
    /* 0x238 */ UiAnimPlayer* player;
    /* 0x23C */ char unk_23C[0x50];
    /* 0x28C */ UiAnim* anim;
} Unk1C1118;

extern "C" {

void FUN_001c1118(Unk1C1118* self, s32 frame) {
    if (frame >= 0) {
        UiAnimPlayer_SetAnim(self->player, self->anim);
        UiAnimPlayer_SetFrame(self->player, frame);
    } else {
        UiAnimPlayer_SetAnim(self->player, NULL);
    }
}
}
