/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rd/z_en_rd.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's frame counts: the
 * Sun's Song stuns for 900 frames (mm's 600), and the color filters last 383 and 60 frames (mm's 255 and 40). */
#include "game/actors/En_Rd/z_en_rd.h"

extern "C" {

void EnRd_SetupStunned(EnRd* self) {
    self->action = EN_RD_ACTION_STUNNED;
    self->stunTimer = 10;
    self->actor.speed = 0.0f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    if (gCommonData.sunsSongState != SUNSSONG_INACTIVE) {
        self->stunnedBySunsSong = true;
        self->sunsSongStunTimer = 900;
        Actor_PlaySfx(&self->actor, NA_SE_EN_LIGHT_ARROW_HIT);
        Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_GRAY, COLORFILTER_INTENSITY_FLAG | 200,
                             COLORFILTER_BUFFLAG_OPA, 383);
    } else if (self->damageEffect == EN_RD_DMGEFF_STUN) {
        Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_BLUE, 200, COLORFILTER_BUFFLAG_OPA, 60);
    } else if (self->damageEffect == EN_RD_DMGEFF_ZORA_MAGIC) {
        Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_BLUE, 200, COLORFILTER_BUFFLAG_OPA, 60);
    }
    self->actionFunc = EnRd_Stunned;
}
}
