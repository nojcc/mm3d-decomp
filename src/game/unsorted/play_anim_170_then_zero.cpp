/* armcc 5.04 b82 matched TU. */
/* FUN_005f5798 (0x5F5798): plays the animation at +0x170 on the player at +0x17C and clears the word after it. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk5F5798 {
    /* 0x000 */ char unk_0[0x170];
    /* 0x170 */ UiAnim* anim;
    /* 0x174 */ char unk_174[0x8];
    /* 0x17C */ UiAnimPlayer* player;
    /* 0x180 */ s32 unk_180;
} Unk5F5798;

extern "C" {

void FUN_005f5798(Unk5F5798* self) {
    UiAnimPlayer_Play(self->player, self->anim, 0, 0.0f);
    self->unk_180 = 0;
}
}
