/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Akindonuts/z_en_akindonuts.c.
 * func_80BEEE10, in its own unit so the one-caller statics in z_en_akindonuts.cpp stay inlined.
 * MM3D's: the animation change is FUN_00315444. */
#include "game/actors/En_Akindonuts/z_en_akindonuts.h"

extern "C" {

void func_80BEEE10(EnAkindonuts* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 3, 0x7D0, 0);
    self->actor.world.rot.y = self->actor.shape.rot.y;

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->unk_2DC(self, play);
        self->actionFunc = func_80BEEFA8;
    } else if (((self->actor.xzDistToPlayer < 100.0f) && (self->actor.playerHeightRel < 50.0f) &&
                (self->actor.playerHeightRel > -50.0f)) ||
               self->actor.isLockedOn) {
        Actor_OfferTalk(&self->actor, play, 100.0f);
    } else if (!(self->actor.playerHeightRel < 50.0f && self->actor.playerHeightRel > -50.0f) ||
               !(self->actor.xzDistToPlayer < 200.0f)) {
        self->animIndex = ENAKINDONUTS_ANIM_4;
        FUN_00315444(&self->skelAnime, sEnAkindonutsAnimationInfo, ENAKINDONUTS_ANIM_4);
        self->actionFunc = func_80BEEB20;
    }
}
}
