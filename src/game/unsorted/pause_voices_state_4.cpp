/* armcc 5.04 b82 matched TU. */
/* FUN_005daa34 (0x5DAA34): pauses the player's voices once and sets its state to 4. Written from the game's code. */
#include "global.h"

typedef struct Unk5DAA34 {
    /* 0x000 */ char unk_000[0x94];
    /* 0x094 */ u8 unk_094;
    /* 0x095 */ char unk_095[0x9F];
    /* 0x134 */ u8 unk_134;
    /* 0x135 */ char unk_135[0x3];
    /* 0x138 */ u8 unk_138;
    /* 0x139 */ u8 unk_139;
    /* 0x13A */ char unk_13A[0x6E];
    /* 0x1A8 */ void* unk_1A8;
} Unk5DAA34;

extern "C" {

void FUN_005daa34(Unk5DAA34* self) {
    if (self->unk_139 != 0) {
        return;
    }
    if (self->unk_094 != 4) {
        if (self->unk_1A8 != NULL && self->unk_138 == 0) {
            FUN_001da174(self->unk_1A8, 1);
        }
        self->unk_094 = 4;
    }
    self->unk_134 = 0;
}
}
