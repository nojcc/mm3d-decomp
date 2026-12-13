/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bigpamet/z_en_bigpamet.c.
 * func_80A2844C. Its own file, so the other units' statics stay inlined.
 * MM3D's: the skeleton update is SkelAnime_Update, the turn is Math_ScaledStepToS by 0x400, and
 * standing on the snapper tails to func_80A28E40. */
#include "game/actors/En_Bigpamet/z_en_bigpamet.h"

extern "C" {

void func_80A2844C(EnBigpamet* self, PlayState* play) {
    SkelAnime_Update(&self->snapperSkelAnime);
    if (self->actor.parent->params == GEKKO_RETURN_TO_SNAPPER) {
        Math_ScaledStepToS(&self->actor.shape.rot.y, Actor_WorldYawTowardActor(&self->actor, self->actor.parent),
                           0x400);
        self->actor.world.rot.y = self->actor.shape.rot.y;
    } else if (self->actor.parent->params == GEKKO_JUMP_ON_SNAPPER) {
        self->actor.speed = 0.0f;
    } else if (self->actor.parent->params == GEKKO_ON_SNAPPER) {
        func_80A28E40(self);
    }
}
}
