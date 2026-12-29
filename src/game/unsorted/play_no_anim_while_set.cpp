/* armcc 5.04 b82 matched TU. */
/* FUN_00601f4c (0x601F4C): stops the player at +0x1B0 when the byte at +0x170 is set. Written from the game's code. */
#include "global.h"

typedef struct Unk601F4C {
    /* 0x000 */ char unk_000[0x170];
    /* 0x170 */ u8 unk_170;
    /* 0x174 */ char unk_174[0x3C];
    /* 0x1B0 */ UiAnimPlayer* player;
} Unk601F4C;

extern "C" {

void FUN_00601f4c(Unk601F4C* self) {
    if (self->unk_170) {
        UiAnimPlayer_Play(self->player, NULL, 0, 0.0f);
    }
}
}
