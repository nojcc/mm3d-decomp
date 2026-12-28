/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Snowwd/z_en_snowwd.c: FUN_003d56a4, mm's EnSnowwd_Destroy by the destroy
 * slot of the actor's profile (0x6837BC). `this` is `self`. MM3D's also frees the model.
 * EnSnowwd_Idle is the action that the profile's init function (0x3D55E8) sets. MM3D's timer starts at 32 (mm's 21, 30
 * frames a second), the drop table is tested with <= 15 (mm's < 16), dust falls only while bit 0 of params is clear
 * (mm's always), sAccel and sVelocity are built on first use (Vec3fCtor; mm's are constant data), and FUN_002130a4 is
 * mm's CollisionCheck_SetOC. It takes play as play2, with mm's usual alias where mm's own has `s32 pad;`: play2 goes to
 * every call that takes play whole.
 * FUN_00432124 is mm's EnSnowwd_Update by the update slot of the actor's profile.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Snowwd/z_en_snowwd.h"

extern "C" {

void FUN_003d56a4(Actor* thisx, PlayState* play) {
    EnSnowwd* self = (EnSnowwd*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_004d196c(self, &self->model, NULL);
}

void EnSnowwd_Idle(EnSnowwd* self, PlayState* play2) {
    static Vec3fCtor sAccel(0.0f, 0.0f, 0.0f);
    static Vec3fCtor sVelocity(0.0f, -4.0f, 0.0f);
    static Color_RGBA8 sPrimColor = { 255, 255, 255, 255 };
    static Color_RGBA8 sEnvColor = { 200, 200, 220, 0 };
    PlayState* play = play2;
    Actor* thisx = &self->actor;
    f32 wobbleAmplitude;
    Vec3f pos;

    if (self->collider.base.acFlags & AC_HIT) {
        self->collider.base.acFlags &= ~AC_HIT;
        Actor_PlaySfx(thisx, NA_SE_IT_REFLECTION_WOOD);
    }
    if (thisx->home.rot.y != 0) {
        self->timer = 32;
        thisx->home.rot.y = 0;
        if (!SNOWWD_DROPPED_COLLECTIBLE(&self->actor)) {
            if (SNOWWD_GET_DROP_TABLE(&self->actor) <= 15) {
                CopyF32(&pos.x, &thisx->world.pos.x);
                pos.y = thisx->world.pos.y;
                CopyF32(&pos.z, &thisx->world.pos.z);
                pos.y += 200.0f;
                Item_DropCollectibleRandom(play2, NULL, &pos, SNOWWD_GET_DROP_TABLE(&self->actor) * DROP_TABLE_SIZE);
            }
            SNOWWD_DROPPED_COLLECTIBLE(&self->actor) = true;
        }
    }
    if (thisx->xzDistToPlayer < 600.0f) {
        Collider_UpdateCylinder(thisx, &self->collider);
        CollisionCheck_SetAC(play2, &play->colChkCtx, &self->collider.base);
        FUN_002130a4(play2, &play->colChkCtx, &self->collider.base);
    }

    // Wobble from impact and dust particles
    if (self->timer > 0) {
        self->timer--;
        wobbleAmplitude = Math_SinS((self->timer ^ 0xFFFF) * 0x3332) * 250.0f;
        thisx->shape.rot.x = Math_CosS(thisx->yawTowardsPlayer - thisx->shape.rot.y) * wobbleAmplitude;
        thisx->shape.rot.z = Math_SinS(thisx->yawTowardsPlayer - thisx->shape.rot.y) * wobbleAmplitude;
        if (!(thisx->params & 1)) {
            CopyF32(&pos.x, &thisx->world.pos.x);
            CopyF32(&pos.y, &thisx->world.pos.y);
            CopyF32(&pos.z, &thisx->world.pos.z);
            pos.x += Rand_CenteredFloat(80.0f);
            pos.y += 100.0f + Rand_ZeroFloat(30.0f);
            pos.z += Rand_CenteredFloat(80.0f);
            func_800B0EB0(play2, &pos, &sVelocity, &sAccel, &sPrimColor, &sEnvColor, 200, 10, 20);
        }
    }
}

void FUN_00432124(Actor* thisx, PlayState* play) {
    EnSnowwd* self = (EnSnowwd*)thisx;

    self->actionFunc(self, play);
}
}
