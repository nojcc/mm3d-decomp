/* armcc 5.04 b82 matched TU. */
/* FUN_004ebebc (0x4EBEBC): tells the actor whether the player wears mask 15. Written from the game's code. */
#include "global.h"

typedef struct Unk4EBEBC {
    /* 0x000 */ char unk_000[0x2FE];
    /* 0x2FE */ s16 unk_2FE;
    /* 0x300 */ char unk_300[0x2];
    /* 0x302 */ s16 unk_302;
} Unk4EBEBC;

typedef struct Unk4EBEBCP {
    /* 0x000 */ char unk_000[0x20B];
    /* 0x20B */ u8 mask;
} Unk4EBEBCP;

typedef struct Unk4EBEBCG {
    /* 0x0000 */ char unk_0000[0x20DC];
    /* 0x20DC */ Unk4EBEBCP* player;
} Unk4EBEBCG;

extern "C" {

void FUN_004ebebc(Unk4EBEBC* self, Unk4EBEBCG* play) {
    if (!FUN_004e45b8(self, play, play->player->mask == 15, 300.0f)) {
        self->unk_2FE = 0;
        self->unk_302 = 0;
    }
}
}
