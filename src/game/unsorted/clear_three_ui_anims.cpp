/* armcc 5.04 b82 matched TU. */
/* FUN_005f1754 (0x5F1754): clears the animations of the players at +0x230, +0x238 and +0x234 when its argument is 0,
 * then stores it in the byte at +0x2DE. Written from the game's code. */
#include "global.h"

typedef struct Unk5F1754 {
    /* 0x0 */ char unk_0[0x230];
    /* 0x230 */ UiAnimPlayer* playerA;
    /* 0x234 */ UiAnimPlayer* playerC;
    /* 0x238 */ UiAnimPlayer* playerB;
    /* 0x23C */ char unk_23C[0xA2];
    /* 0x2DE */ u8 unk_2DE;
} Unk5F1754;

extern "C" {

void FUN_005f1754(Unk5F1754* self, u8 value) {
    if (value == 0) {
        UiAnimPlayer_SetAnim(self->playerA, NULL);
        UiAnimPlayer_SetAnim(self->playerB, NULL);
        UiAnimPlayer_SetAnim(self->playerC, NULL);
    }
    self->unk_2DE = value;
}
}
