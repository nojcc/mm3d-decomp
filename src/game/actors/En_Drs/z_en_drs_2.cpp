/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Drs/z_en_drs.c. FUN_00397edc (0x397EDC): mm's EnDrs_Update by the update slot of the
 * actor's profile (id 0x230). Body as mm's but for `this`, which is `self`. */
#include "game/actors/En_Drs/z_en_drs.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words off: the game saves play to r5 one instruction later, after loading the action.
void FUN_00397edc(Actor* thisx, PlayState* play) {
    EnDrs* self = (EnDrs*)thisx;

    self->actionFunc(self, play);
    if (self->actor.draw != NULL) {
        SkelAnime_Update(&self->skelAnime);
        Collider_UpdateCylinder(&self->actor, &self->collider);
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    }
}
#endif
}
