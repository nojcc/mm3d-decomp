/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Poh/z_en_poh.c: func_80B2D6EC.
 * A unit of its own so func_80B2C9B8 (defined in z_en_poh.cpp) stays a call. SkelAnime_Update is FUN_004cfab0, and
 * func_80B2CD14 is inlined: it resets the animation through FUN_00512ba4 and stores the play speed, skelAnime.unk_89,
 * the action, unk_18E and the speed in that order. */
#include "game/actors/En_Poh/z_en_poh.h"

extern "C" {

#ifdef NON_MATCHING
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
