/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bigslime/z_en_bigslime.c.
 * FUN_002a9ba4 (0x2A9BA4) is mm's EnBigslime_SetupRise. MM3D's: FUN_0051719c sets the swim animation at speed 1.5; if
 * animation 1 is playing, it sets it at -2.0 and playSpeed is then made 1.5 (0x2A9BB0 to 0x2A9BCC, 0x2A9C48 to
 * 0x2A9C60); unk_89 is set (0x2A9BDC); the gravity and the vertical speed are cleared before riseCounter and atFlags
 * (0x2A9C0C to 0x2A9C24). FUN_0043cee0 is where mm calls EnBigslime_SetTargetVtxToThinCone, and FUN_00522288 is mm's
 * EnBigslime_Rise.
 * FUN_003808c8 (0x3808C8): see the comment on it. */
#include "game/actors/En_Bigslime/z_en_bigslime.h"

extern "C" {

void FUN_002a9ba4(EnBigslime* self) {
    if (self->skelAnime.unk_3C.animation == 1) {
        FUN_0051719c(&self->skelAnime, GEKKO_ANIM_SWIM_FORWARD, -2.0f);
        self->skelAnime.unk_3C.playSpeed = 1.5f;
    } else {
        FUN_0051719c(&self->skelAnime, GEKKO_ANIM_SWIM_FORWARD, 1.5f);
    }
    SkelAnime_SetUnk89(&self->skelAnime, 1);
    EnBigslime_GekkoSfxOutsideBigslime(self, NA_SE_EN_FROG_JUMP_ABOVE);
    EnBigslime_GekkoSfxOutsideBigslime(self, NA_SE_EN_UTSUBO_APPEAR_TRG);
    Actor_PlaySfx(&self->actor, NA_SE_EN_B_SLIME_JUMP1);
    self->actor.gravity = 0.0f;
    self->actor.velocity.y = 0.0f;
    self->riseCounter = 0;
    self->bigslimeCollider[0].base.atFlags &= ~AT_ON;
    FUN_0043cee0(self);
    self->actor.world.rot.y = self->gekkoRot.y;
    self->actionFunc = FUN_00522288;
}

// mm's EnBigslime_SetDynamicVtxThrowPlayer. MM3D's: the loop over the vertices is gone; the scale's steps read
// invThrowPlayerTimer before it is set (0x380904, 0x380914; a bug of MM3D's), as it is set only after
// EnBigslime_CheckVtxWallBoundaries (0x38093C); then it moves gekkoPosOffset to 0 (0x38092C to 0x380968), as mm's
// EnBigslime_WindupThrowPlayer does.
void FUN_003808c8(EnBigslime* self, PlayState* play) {
    f32 invThrowPlayerTimer;

    self->throwPlayerTimer--;
    if (self->throwPlayerTimer > 0) {
        self->actor.scale.x = F32_LERPIMP(self->actor.scale.x, 0.2f, invThrowPlayerTimer);
        self->actor.scale.y = F32_LERPIMP(self->actor.scale.y, 0.05f, invThrowPlayerTimer);
        self->actor.scale.z = self->actor.scale.x;
        EnBigslime_CheckVtxWallBoundaries(self);

        invThrowPlayerTimer = 1.0f / self->throwPlayerTimer;
        self->gekkoPosOffset.x -= self->gekkoPosOffset.x * invThrowPlayerTimer;
        self->gekkoPosOffset.y -= self->gekkoPosOffset.y * invThrowPlayerTimer;
        self->gekkoPosOffset.z -= self->gekkoPosOffset.z * invThrowPlayerTimer;
    }

    if (self->throwPlayerTimer == 0) {
        FUN_002a9ba4(self);
    }
}
}
