/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Knight/z_en_knight.c.
 * EnKnight_JumpAttack. `this` is `self`. The blur is drawn while timers[0] is 3 to 8, and cleared otherwise.
 * The skeleton update is FUN_004cfab0. unk_10C4 picks the landing animation 26, otherwise 81. */
#include "game/actors/En_Knight/z_en_knight.h"

extern "C" {

void EnKnight_JumpAttack(EnKnight* self, PlayState* play) {
    if ((self->timers[0] >= 3) && (self->timers[0] <= 8)) {
        self->blureAlpha = 255.0f;
        self->blureTranslation.x = -19.0f;
        self->blureTranslation.y = 46.0f;
        self->blureTranslation.z = 17.0f;
        self->blureRotation.x = -0.5497787f;
        self->blureRotation.y = 2.9059734f;
        self->blureRotation.z = -1.1780972f;
    } else {
        self->blureAlpha = 0.0f;
    }

    FUN_004cfab0(&self->skelAnime);
    if (FUN_004cfac0(&self->skelAnime, self->animEndFrame, 2.0f / 3)) {
        s32 anim = 81;

        if (self->unk_10C4 != 0) {
            anim = 26;
        }
        FUN_00515538(&self->skelAnime, (struct AnimationHeader*)anim, 0.0f);
        Actor_PlaySfx(&self->actor, self->attackSfx);
        self->animEndFrame = 1000.0f;
    }

    self->actor.speed = 0.0f;
    if ((self->actor.velocity.y <= 0.0f) && (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        self->animMovementZ = 0.0f;
        self->animMovementX = 0.0f;
        Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_ATTACK);
    }

    if (self->timers[0] == 0) {
        EnKnight_SetupWait(self, play);
    }

    self->swordColliderActive = true;
}
}
