/* armcc 5.04 b82 matched TU. */
/* FUN_004ae7b0 (0x4AE7B0): clears bit 0 of the actor's flags and kills it when the halfword at +0x1FE is 0. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk4AE7B0 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x6];
    /* 0x1FE */ u16 unk_1FE;
} Unk4AE7B0;

extern "C" {

void FUN_004ae7b0(Unk4AE7B0* self) {
    self->actor.flags &= ~1;
    if (self->unk_1FE == 0) {
        Actor_Kill(&self->actor);
    }
}
}
