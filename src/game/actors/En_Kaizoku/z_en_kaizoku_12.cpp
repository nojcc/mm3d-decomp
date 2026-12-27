/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Kaizoku/z_en_kaizoku.c.
 * EnKaizoku_Jump, in its own unit with the dust's four values. `this` is `self`. MM3D's:
 * - FUN_004ab850 gives the current frame (0x2FE094).
 * - The dust's velocity and acceleration are statics of EnKaizoku_SpawnVerticalFootDust, built on first use (guards at
 *   0x67B2AC and 0x67B2A8, tested at 0x2FE0D8 and 0x2FE108). mm has them, and the two colors, at file scope; the
 *   colors follow the guards in the game's data, so they are the function's too.
 * - On landing the yaw and the height are set first, then the three materials, speed, velocity.y and shape.rot.x
 *   (0x2FE22C to 0x2FE258), where mm has the materials, shape.rot.x, the yaw, speed, velocity.y and the height.
 * - The floor's height is copied through a core register (0x2FE234), so that copy is CopyF32 (CONTRIBUTING section 6).
 * - EnKaizoku_SetupSlashInline is mm's EnKaizoku_SetupSlash, inlined here; the game also has it out of line
 *   (0x2FF6E8). It clears AT_BOUNCED and the speed before spinAttackState and stops the breath sound at world.pos,
 * where mm has projectedPos. */
#include "game/actors/En_Kaizoku/z_en_kaizoku.h"

extern "C" {

static void EnKaizoku_SpawnVerticalFootDust(PlayState* play, Vec3f* pos) {
    static Vec3fCtor sKaizokuDustVelocity(0.0f, -1.5f, 0.0f);
    static Vec3fCtor sKaizokuDustAccel(0.0f, -0.2f, 0.0f);
    static Color_RGBA8 sKaizokuDustPrimColor = { 200, 160, 120, 255 };
    static Color_RGBA8 sKaizokuDustEnvColor = { 130, 90, 50, 255 };

    EffectSsKirakira_SpawnSmall(play, pos, &sKaizokuDustVelocity, &sKaizokuDustAccel, &sKaizokuDustPrimColor,
                                &sKaizokuDustEnvColor);
}

static void EnKaizoku_SetupSlashInline(EnKaizoku* self) {
    EnKaizoku_ChangeAnim(self, KAIZOKU_ANIM_SLASH_ATTCK);
    self->swordCollider.base.atFlags &= ~AT_BOUNCED;
    self->actor.speed = 0.0f;
    self->spinAttackState = 0;
    AudioSfx_StopByPosAndId(&self->actor.world.pos, NA_SE_EN_PIRATE_BREATH);
    self->action = KAIZOKU_ACTION_SLASH;
    self->actionFunc = EnKaizoku_Slash;
}

void EnKaizoku_Jump(EnKaizoku* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 1, 0xFA0, 1);
    if (self->actor.velocity.y >= 5.0f) {
        EnKaizoku_SpawnVerticalFootDust(play, &self->leftFootPos);
        EnKaizoku_SpawnVerticalFootDust(play, &self->rightFootPos);
    }

    self->animationsDisabled = false;
    if ((curFrame >= self->animEndFrame) &&
        (self->actor.bgCheckFlags & (BGCHECKFLAG_GROUND | BGCHECKFLAG_GROUND_TOUCH))) {
        self->actor.world.rot.y = self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
        CopyF32(&self->actor.world.pos.y, &self->actor.floorHeight);
        self->bodyCollider.elem.elemMaterial = ELEM_MATERIAL_UNK1;
        self->bodyCollider.base.colMaterial = COL_MATERIAL_HIT3;
        self->swordCollider.elem.elemMaterial = ELEM_MATERIAL_UNK2;
        self->actor.speed = 0.0f;
        self->actor.velocity.y = 0.0f;
        self->actor.shape.rot.x = 0;
        EnKaizoku_SetupSlashInline(self);
    }
}
}
