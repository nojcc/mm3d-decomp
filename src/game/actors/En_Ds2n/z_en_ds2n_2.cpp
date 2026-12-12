/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ds2n/z_en_ds2n.c.
 * EnDs2n_Update, with EnDs2n_UpdateEyes inlined. Function bodies as mm's but for `this`, which is `self` in
 * C++ as in zeldaret/oot3d, and MM3D's: the skeleton update is FUN_004cfab0, and the blink test is
 * nextBlinkTime > 2 (mm's >= 3). Actor_TrackPlayer takes the focus position as Vec3fArg. */
#include "game/actors/En_Ds2n/z_en_ds2n.h"

extern "C" {

#ifdef NON_MATCHING
// 2 off, the game's length. mov r4, r0 (self) is scheduled before mov r5, r1 (play); armcc writes play first.
static void EnDs2n_UpdateEyes(EnDs2n* self) {
    s16 nextBlinkTime = self->blinkTimer - 1;

    if (nextBlinkTime > 2) {
        self->blinkState = 0;
        self->blinkTimer = nextBlinkTime;
    } else if (nextBlinkTime == 0) {
        self->blinkState = 2;
        self->blinkTimer = (s32)(Rand_ZeroOne() * 60.0f) + 20;
    } else {
        self->blinkState = 1;
        self->blinkTimer = nextBlinkTime;
    }
}

void EnDs2n_Update(Actor* thisx, PlayState* play) {
    EnDs2n* self = (EnDs2n*)thisx;

    self->actionFunc(self, play);
    Actor_MoveWithGravity(&self->actor);
    FUN_004cfab0(&self->skelAnime);
    Actor_TrackPlayer(play, &self->actor, &self->headRot, &self->torsoRot, self->actor.focus.pos);
    EnDs2n_UpdateEyes(self);
}
#endif
}
