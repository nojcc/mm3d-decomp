/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Pametfrog/z_en_pametfrog.c.
 * EnPametfrog_SetupRearOnSnapper's out-of-line copy. z_en_pametfrog.cpp keeps its own static, which LandOnSnapper
 * inlines. Animations are indices (FUN_0050f550), and the byte at 0x281 is cleared. */
#include "game/actors/En_Pametfrog/z_en_pametfrog.h"

extern "C" {

#ifdef NON_MATCHING
// 9 off, same size. The four trailing stores are reordered: the game stores unk_281, the attention flag,
// params, then the action.
void EnPametfrog_SetupRearOnSnapper(EnPametfrog* self) {
    if (self->actionFunc == EnPametfrog_RearOnSnapperRise) {
        FUN_0050f550(&self->skelAnime, GEKKO_ANIM_WIGGLE);
    } else if (self->actionFunc == EnPametfrog_RearOnSnapperWave) {
        FUN_0050f550(&self->skelAnime, GEKKO_ANIM_LAND_ON_SNAPPER);
    } else {
        FUN_0050f550(&self->skelAnime, GEKKO_ANIM_STANDING_IDLE);
    }

    self->unk_281 = 0;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actor.params = GEKKO_ON_SNAPPER;
    self->actionFunc = EnPametfrog_RearOnSnapper;
}
#endif
}
