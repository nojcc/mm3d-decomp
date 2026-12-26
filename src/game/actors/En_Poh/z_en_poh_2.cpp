/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Poh/z_en_poh.c: func_80B2D6EC.
 * A unit of its own so func_80B2C9B8 (defined in z_en_poh.cpp) stays a call. SkelAnime_Update is FUN_004cfab0, and
 * func_80B2CD14 is inlined: it resets the animation through FUN_00512ba4 and stores the play speed, skelAnime.unk_89,
 * the action, unk_18E and the speed in that order. */
#include "game/actors/En_Poh/z_en_poh.h"

extern "C" {

#ifdef NON_MATCHING
// 19 words off, one short: the zero is kept in r0, where the game sets it in r1 and copies it to r0 so the byte and
// the halfword can both be stored after r1 is reused for the action pointer. play stays in r6, where the game keeps
// it in r5 and uses r6 for the actor+0x200 base.
static void func_80B2CD14(EnPoh* self) {
    FUN_00512ba4(&self->skelAnime, 2);
    self->skelAnime.unk_3C.playSpeed = 1.0f;
    self->skelAnime.unk_89 = 0;
    self->actionFunc = func_80B2CD64;
    self->unk_18E = 0;
    self->actor.speed = 2.0f;
}

void func_80B2D6EC(EnPoh* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (Math_ScaledStepToS(&self->actor.world.rot.y, self->unk_192, 0x71C)) {
        func_80B2CB60(self);
    }

    if (self->actor.xzDistToPlayer < 200.0f) {
        func_80B2CD14(self);
    }

    func_80B2C9B8(self, play);
}
#endif
}
