/* armcc 5.04 b82 matched TU. */
/* FUN_00283910 (0x283910): goes away while the player has the state 2, or after three frames. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk283910 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xCC];
    /* 0x2C4 */ u8 timer;
    /* 0x2C5 */ u8 kind;
} Unk283910;

extern "C" {

void FUN_00283910(Unk283910* self, PlayState* play) {
    if (FUN_002f3c4c(play)->stateFlags1 & 2) {
        Actor_Kill(&self->actor);
        return;
    }
    self->timer++;
    if (self->kind == 3) {
        Actor_Kill(&self->actor);
    }
}
}
