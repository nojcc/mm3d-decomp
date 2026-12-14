/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bigpamet/z_en_bigpamet.c.
 * Its own unit: z_en_bigpamet_2.cpp has a static copy that is inlined into func_80A28E98.
 * The retreat animation is index 5, through FUN_00515538. The stores are speed, unk_CD8, unk_CD4,
 * then unk_29E; mm's order is 14 off. `this` is `self`. */
#include "game/actors/En_Bigpamet/z_en_bigpamet.h"

extern "C" {

void func_80A284E4(EnBigpamet* self) {
    FUN_00515538(&self->snapperSkelAnime, (struct AnimationHeader*)5, -3.0f);
    self->actor.speed = 0.0f;
    self->unk_CD8 = 1.0f;
    self->unk_CD4 = 1.0f;
    self->unk_29E = 0;
    Actor_PlaySfx(&self->actor, NA_SE_EN_B_PAMET_VOICE);
    Actor_PlaySfx(self->actor.parent, NA_SE_EN_FROG_VOICE1);
    self->actionFunc = func_80A2855C;
}
}
