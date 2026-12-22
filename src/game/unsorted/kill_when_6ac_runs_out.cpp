/* armcc 5.04 b82 matched TU. */
/* FUN_005390b0 (0x5390B0): counts the word at +0x6AC down and kills the actor when it reaches 0. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk5390B0 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4B4];
    /* 0x6AC */ s32 timer;
} Unk5390B0;

extern "C" {

void FUN_005390b0(Unk5390B0* self) {
    if (--self->timer == 0) {
        Actor_Kill(&self->actor);
    }
}
}
