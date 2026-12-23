/* armcc 5.04 b82 matched TU. */
/* FUN_0046451c (0x46451C): runs the init chain at D_0068805C, sets up the shape and clears the byte at +0x28C. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk46451C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x94];
    /* 0x28C */ u8 unk_28C;
} Unk46451C;

extern "C" {

void FUN_0046451c(Unk46451C* self, PlayState* play) {
    Actor_ProcessInitChain(&self->actor, D_0068805C);
    ActorShape_Init(&self->actor.shape, 0.0f, NULL, 0.0f);
    self->unk_28C = 0;
}
}
