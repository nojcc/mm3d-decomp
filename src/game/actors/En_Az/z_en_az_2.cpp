/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Az/z_en_az.c:
 * func_80A95E88. Its own file so the statics in z_en_az.cpp stay inlined.
 * MM3D's: the skeleton update is FUN_004cfab0, and the locked-on handoff is inlined.
 */
#include "game/actors/En_Az/z_en_az.h"

#define NA_SE_EV_BEAVER_SWIM_HAND 0x100035F
#define NA_SE_EV_BEAVER_SWIM_MOTOR 0x100035E // mm's NA_SE_EV_BEAVER_SWIM_MOTOR - SFX_FLAG

extern "C" {

#ifdef NON_MATCHING
// 28 words off, one short. curFrame < playSpeed is a direct compare; the game subtracts the speed and compares with
// zero. The locked-on stores also run in mm's order.
void func_80A95E88(EnAz* self, PlayState* play) {
    SubS_ActorPathing_Update(play, &self->unk_300, func_80A982E0, func_80A95B34, FUN_005451d4,
                             SubS_ActorPathing_SetNextPoint);
    if (self->actor.depthInWater > 8.0f) {
        if (self->unk_374 & 2) {
            if ((self->skelAnime.unk_3C.curFrame < self->skelAnime.unk_3C.playSpeed) &&
                (self->skelAnime.unk_3C.curFrame >= 0.0f)) {
                Actor_PlaySfx(&self->actor, NA_SE_EV_BEAVER_SWIM_HAND);
            }
        } else {
            Actor_PlaySfx_Flagged(&self->actor, NA_SE_EV_BEAVER_SWIM_MOTOR);
        }
    }
    if (!(self->unk_374 & 0x2000)) {
        FUN_004cfab0(&self->skelAnime);
    }
    self->unk_374 &= ~0x2000;
    if (self->actor.isLockedOn) {
        func_800BE33C(&self->actor.world.pos, &self->actor.home.pos, &self->actor.world.rot, false);
        self->unk_39E = 0;
        self->actor.shape.rot.y = self->actor.world.rot.y;
        self->actionFunc = func_80A95FE8;
    }
}
#endif
}
