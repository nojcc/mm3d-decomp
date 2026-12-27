/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Ik/z_en_ik.c: EnIk_VerticalAttack, with EnIk_SetupTakeOutAxe inlined. `this` is `self`.
 * MM3D's: the frames are 12, 20, 26, 22 and 28 where mm has 7, 15, 21, 13 and 23 (0x3BC1D8, 0x3BC204, 0x3BC238,
 * 0x3BC2E0, 0x3BC2FC); the lunge is a sine in steps of M_PIf / 12, mm's M_PIf / 20 (0x3BC32C); there is no
 * Rumble_Request (0x3BC2C4); FUN_004d19ec reads the frame and FUN_0022dc60 is its test, with a step of 2/3 (0x3BC1D4,
 * 0x3BC20C); FUN_00237624, with an 8, is where mm calls CollisionCheck_SpawnShieldParticles (0x3BC2D4); particlePos.y
 * is copied through a core register, CopyF32 (0x3BC298); and the animation is an index (0x3BC3AC). */
#include "game/actors/En_Ik/z_en_ik.h"

extern "C" {

static void EnIk_SetupTakeOutAxe(EnIk* self) {
    FUN_0050f550(&self->skelAnime, (struct AnimationHeader*)2);
    Actor_PlaySfx(&self->actor, NA_SE_EN_IRONNACK_PULLOUT);
    self->actionFunc = EnIk_TakeOutAxe;
}

void EnIk_VerticalAttack(EnIk* self, PlayState* play) {
    Vec3f particlePos;

    self->timer++;
    if (!(FUN_004d19ec(&self->skelAnime) < 12.0f) || !EnIk_IsChangingAction(self, play)) {
        if (FUN_0022dc60(&self->skelAnime, 20.0f, 2.0f / 3.0f)) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_IRONNACK_SWING_AXE);

        } else if (FUN_0022dc60(&self->skelAnime, 26.0f, 2.0f / 3.0f)) {
            particlePos.x = self->actor.world.pos.x + (Math_SinS(self->actor.shape.rot.y + 0x6A4) * 70.0f);
            particlePos.z = self->actor.world.pos.z + (Math_CosS(self->actor.shape.rot.y + 0x6A4) * 70.0f);
            CopyF32(&particlePos.y, &self->actor.world.pos.y);
            Actor_PlaySfx(&self->actor, NA_SE_EN_IRONNACK_HIT_GND);
            Camera_AddQuake(GET_ACTIVE_CAM(play), 2, 25, 5);
            FUN_00237624(play, &particlePos, 8);
        }

        if ((FUN_004d19ec(&self->skelAnime) > 22.0f) && (FUN_004d19ec(&self->skelAnime) < 28.0f)) {
            self->colliderQuad.base.atFlags |= AT_ON;
            if (self->drawArmorFlags != 0) {
                self->actor.speed = Math_SinF((FUN_004d19ec(&self->skelAnime) - 22.0f) * (M_PIf / 12)) * 10.0f;
            }
        } else {
            self->colliderQuad.base.atFlags &= ~AT_ON;
            self->actor.speed = 0.0f;
        }

        if ((self->drawArmorFlags) && (FUN_004d19ec(&self->skelAnime) < 22.0f)) {
            Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x5DC);
            self->actor.world.rot.y = self->actor.shape.rot.y;
        }

        if (SkelAnime_Update(&self->skelAnime)) {
            EnIk_SetupTakeOutAxe(self);
        }
    }
}
}
