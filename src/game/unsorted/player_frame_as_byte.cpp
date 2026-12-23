/* armcc 5.04 b82 matched TU. */
/* FUN_006122e0 (0x6122E0): returns the frame of the player at +0x190 as a byte. Written from the game's code. */
#include "global.h"
#include "z3Dlayout.h"

typedef struct Unk6122E0Player {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ f32 frame;
} Unk6122E0Player;

typedef struct Unk6122E0 {
    /* 0x000 */ char unk_000[0x190];
    /* 0x190 */ Unk6122E0Player* player;
} Unk6122E0;

extern "C" {

u8 FUN_006122e0(Unk6122E0* self) {
    return self->player->frame;
}
}
