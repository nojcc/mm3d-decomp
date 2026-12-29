/* armcc 5.04 b82 matched TU. */
/* FUN_00191e74 (0x191E74): plays the animation at +0x184 on the player at +0x174 up to a frame. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk191E74 {
    /* 0x000 */ char unk_000[0x174];
    /* 0x174 */ UiAnimPlayer* player;
    /* 0x178 */ char unk_178[0xC];
    /* 0x184 */ UiAnim* anim;
} Unk191E74;

extern "C" {

void FUN_00191e74(Unk191E74* self, s32 frame) {
    FUN_00191e88(self->player, self->anim, frame);
}
}
