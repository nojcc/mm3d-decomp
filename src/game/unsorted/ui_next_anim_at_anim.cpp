/* armcc 5.04 b82 matched TU. */
/* FUN_005af56c (0x5AF56C): calls FUN_00133b0c, and restarts the animation when it is the one playing. Written from the
 * game's code. */
#include "global.h"
#include "grezzo/ui_layouts.h"

typedef struct Unk5AF56C {
    /* 0x000 */ char unk_000[0x28];
    /* 0x028 */ UiLayout* layout;
    /* 0x02C */ char unk_02C[0x700];
    /* 0x72C */ UiAnimPlayer* player;
    /* 0x730 */ UiAnim* anim;
    /* 0x734 */ UiAnim* nextAnim;
    /* 0x738 */ UiAnimPlayer* player2;
} Unk5AF56C;

extern "C" {

void FUN_005af56c(Unk5AF56C* self) {
    FUN_00133b0c(self->layout);
    if (self->player->anim == self->anim) {
        UiAnimPlayer_Play(self->player, self->nextAnim, 0, 0.0f);
        UiAnimPlayer_SetFrame(self->player2, 0.0f);
    }
}
}
