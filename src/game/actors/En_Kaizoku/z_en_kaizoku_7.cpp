/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Kaizoku/z_en_kaizoku.c.
 * EnKaizoku_Pivot in its own unit: ReactToPlayer is defined in z_en_kaizoku.cpp and DodgeRanged in
 * z_en_kaizoku_3.cpp, and both stay calls. SetupAdvance is inlined. The turn product is computed once,
 * where mm writes it in both branches. There is no playSpeed store. The breath plays when
 * gameplayFrames % 143 is 0; mm tests gameplayFrames & 0x5F. */
#include "game/actors/En_Kaizoku/z_en_kaizoku.h"

extern "C" {

static void EnKaizoku_SetupAdvance(EnKaizoku* self) {
    EnKaizoku_ChangeAnim(self, KAIZOKU_ANIM_WALK);
    self->action = KAIZOKU_ACTION_ADVANCE;
    self->actionFunc = EnKaizoku_Advance;
}

void EnKaizoku_Pivot(EnKaizoku* self, PlayState* play) {
    s16 angleToPlayer;
    s16 turnRate;

    if (!EnKaizoku_DodgeRanged(self, play) && !EnKaizoku_ReactToPlayer(self, play, false)) {
        angleToPlayer = self->actor.yawTowardsPlayer - self->actor.shape.rot.y;
        // The product is computed once. mm writes it in both branches.
        turnRate = TRUNCF_BINANG(angleToPlayer * 0.25f);
        if (angleToPlayer > 0) {
            turnRate += 0x7D0;
        } else {
            turnRate -= 0x7D0;
        }
        self->actor.shape.rot.y += turnRate;
        self->actor.world.rot.y = self->actor.shape.rot.y;

        if (Actor_IsFacingPlayer(&self->actor, 0x1388)) {
            if (Rand_ZeroOne() > 0.8f) {
                EnKaizoku_SetupCircle(self);
            } else {
                EnKaizoku_SetupAdvance(self);
            }
        }
        if ((play->gameplayFrames % 143) == 0) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_PIRATE_BREATH);
        }
    }
}
}
