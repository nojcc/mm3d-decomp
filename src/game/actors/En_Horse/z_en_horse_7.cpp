/* armcc 5.04 b82 matched TU. */
/* FUN_00515590 (0x515590): starts the horse's action 9 with its walking animation, at 1.5 times the speed.
 * FUN_00515f40 (0x515F40): clears the horse's input timers and starts action 15 with its walking animation. Written
 * from the game's code. */
#include "game/actors/En_Horse/z_en_horse.h"

extern "C" {

void FUN_00515590(EnHorse* self) {
    self->action = 9;
    self->unk_F64 = 0;
    if (self->animIndex != 18 && self->animIndex != 19) {
        self->animIndex = 4;
        FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.5f, 0.0f,
                     FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), 2, -3.0f);
    } else {
        FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.5f, 0.0f,
                     FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), 2, 0.0f);
    }
}

// As mm's EnHorse_StartReversing, which mm's EnHorse_StartReversingInterruptable calls after clearing the same timers.
static inline void EnHorse_StartReversing(EnHorse* self) {
    self->action = 15;
    self->animIndex = 4;
    self->unk_F64 = 0;
    FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.5f, 0.0f,
                 FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), 0, -3.0f);
}

void FUN_00515f40(EnHorse* self) {
    self->noInputTimer = 0;
    self->noInputTimerMax = 0;
    EnHorse_StartReversing(self);
}
}
