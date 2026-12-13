/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bigpamet/z_en_bigpamet.c.
 * func_80A28A98, in its own unit so the statics in the other units stay inlined.
 * `this` is `self`.
 * MM3D's: the walk is FUN_00512ba4 of index 0 at speed 2/3, and that setup stores the speed, the action,
 * the yaw and params 1 in that order. The frame is FUN_004d19ec. The other path tails into func_80A284E4. */
#include "game/actors/En_Bigpamet/z_en_bigpamet.h"

extern "C" {

void func_80A284E4(EnBigpamet* self);

void func_80A28A98(EnBigpamet* self, PlayState* play) {
    f32 curFrame;

    Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x600);
    if (SkelAnime_Update(&self->snapperSkelAnime)) {
        if ((self->actor.parent->params == GEKKO_RETURN_TO_SNAPPER) ||
            (self->actor.parent->params == GEKKO_JUMP_ON_SNAPPER)) {
            FUN_00512ba4(&self->snapperSkelAnime, 0);
            self->actor.speed = 2.0f / 3.0f;
            self->actionFunc = func_80A2844C;
            self->actor.world.rot.y = self->actor.shape.rot.y;
            self->actor.params = 1;
        } else {
            func_80A284E4(self);
        }
    } else {
        curFrame = FUN_004d19ec(&self->snapperSkelAnime);
        if (curFrame > 7.0f) {
            self->unk_CD8 = 1.5f - ((curFrame - 7.0f) * (1.0f / 6.0f));
            self->unk_CD4 = 1.5f - ((curFrame - 7.0f) * (1.0f / 6.0f));
        } else {
            self->unk_CD8 = (0.2f * curFrame) + 0.1f;
            self->unk_CD4 = ((1.0f / 14.0f) * curFrame) + 1.0f;
        }
    }
}
}
