/* armcc 5.04 b82 matched TU. */
/* FUN_006025d4 (0x6025D4): plays the animation at +0x184 on the player at +0x170 and clears that of the one at
 * +0x178. FUN_00602604 (0x602604): plays the animation at +0x190 on the player at +0x170 and clears that of the one
 * at +0x178. FUN_00602794 (0x602794): plays the animation at +0x17C on the player at +0x170 and clears that of the
 * one at +0x178. Written from the game's code. */
#include "global.h"

typedef struct Unk6025D4 {
    /* 0x000 */ char unk_000[0x170];
    /* 0x170 */ UiAnimPlayer* player;
    /* 0x174 */ char unk_174[0x4];
    /* 0x178 */ UiAnimPlayer* player2;
    /* 0x17C */ UiAnim* unk_17C;
    /* 0x180 */ char unk_180[0x4];
    /* 0x184 */ UiAnim* unk_184;
    /* 0x188 */ char unk_188[0x8];
    /* 0x190 */ UiAnim* unk_190;
} Unk6025D4;

extern "C" {

void FUN_006025d4(Unk6025D4* self) {
    UiAnimPlayer_Play(self->player, self->unk_184, 0, 0.0f);
    UiAnimPlayer_SetAnim(self->player2, NULL);
}

void FUN_00602604(Unk6025D4* self) {
    UiAnimPlayer_Play(self->player, self->unk_190, 0, 0.0f);
    UiAnimPlayer_SetAnim(self->player2, NULL);
}

void FUN_00602794(Unk6025D4* self) {
    UiAnimPlayer_Play(self->player, self->unk_17C, 0, 0.0f);
    UiAnimPlayer_SetAnim(self->player2, NULL);
}
}
