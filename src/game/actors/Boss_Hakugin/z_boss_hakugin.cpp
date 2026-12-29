/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_Hakugin/z_boss_hakugin.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D's differences:
 * BossHakugin_Throw: the player is released below 15 frames (mm's 10), its actionVar2 is 151 (mm's 100) and it is
 * lifted 20 units (mm's 30); the player's x and z multiply (20.0f * cos) by the sine or cosine, where mm multiplies
 * the other way round.
 * BossHakugin_SetupWait: plays the stationary animation by its index (FUN_00515538); each corner sets shape.rot.y
 * before world.pos (mm sets world.pos.x first); the floor is found with FUN_004c0d6c (mm's
 * BgCheck_EntityRaycastFloor1); stores chargingLightningTranslateZ before frontHalfRotZ and the timer, which is 225
 * (mm's 150 times 1.5).
 * BossHakugin_SpawnSteam: the melting steam's speed is (timer - 45) / 105 (mm's (timer - 30) / 70, both times 1.5).
 * BossHakugin_UpdateSubCam: BossHakugin_StepVector takes MM3D's fourth argument (1.0f), and the camera looks at
 * 50 * 2 / 3 units along its direction (mm's 50). BossHakugin_Vec3fNormalize is static: MM3D inlines it here.
 * BossHakugin_DrawCrushingRocks: the rocks are the first 36 of rockEffects, each with its own model; the scale is also
 * multiplied by unk_28 and 6 (0x4E8CBC), and FUN_002c0f84 is called at the end. */
#include "game/actors/Boss_Hakugin/z_boss_hakugin.h"

extern "C" {

void BossHakugin_Throw(BossHakugin* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 angle;
    f32 cos;

    FUN_004cfab0(&self->skelAnime);
    Math_StepToF(&self->actor.speed, 0.0f, 2.0f);
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->baseRotY, 5, 0x800, 0x100);
    self->actor.world.rot.y = self->actor.shape.rot.y;

    if (self->timer < 15) {
        self->timer--;
        if (self->timer == 0) {
            self->bodyCollider.base.atFlags |= AT_ON;
            self->bodyCollider.base.ocFlags1 |= OC1_ON;
            BossHakugin_SetupRun(self);
        }
    } else if (Math_ScaledStepToS(&self->frontHalfRotZ, -0x800, 0x1C0)) {
        player->av2.actionVar2 = 151;
        player->actor.parent = NULL;
        player->invincibilityTimer = 0;
        player->actor.shape.rot.x = 0;
        func_800B8D50(play, &self->actor, 10.0f, (self->actor.shape.rot.y + 0x8000), 15.0f, 0x10);
        player->actor.world.pos.y += 20.0f;
        self->timer--;
    } else {
        player->av2.actionVar2 = 0;
        angle = -self->headRot.z + 0x1F40;
        player->actor.shape.rot.x = -self->headRot.z + 0x8FC0;

        cos = Math_CosS(angle);
        player->actor.world.pos.x = self->actor.focus.pos.x - ((20.0f * cos) * Math_SinS(self->baseRotY));
        player->actor.world.pos.y = self->actor.focus.pos.y - (Math_SinS(angle) * 20.0f);
        player->actor.world.pos.z = self->actor.focus.pos.z - ((20.0f * cos) * Math_CosS(self->baseRotY));
    }
}

void BossHakugin_SetupWait(BossHakugin* self, PlayState* play) {
    f32 direction;
    s16 atan;

    if (self->actionFunc != BossHakugin_ShootLightning) {
        FUN_00515538(&self->skelAnime, GOHT_ANIM_STATIONARY, -5.0f);
        self->actor.speed = 0.0f;
        atan = Math_Atan2S_XY(self->actor.world.pos.z, self->actor.world.pos.x);

        if (atan < -0x4000) {
            self->actor.shape.rot.y = 0x4000;
            self->actor.world.pos.x = -1200.0f;
            self->actor.world.pos.z = -1200.0f;
        } else if (atan < 0) {
            self->actor.shape.rot.y = -0x8000;
            self->actor.world.pos.x = -1200.0f;
            self->actor.world.pos.z = 1200.0f;
        } else if (atan < 0x4000) {
            self->actor.shape.rot.y = -0x4000;
            self->actor.world.pos.x = 1200.0f;
            self->actor.world.pos.z = 1200.0f;
        } else {
            self->actor.shape.rot.y = 0;
            self->actor.world.pos.x = 1200.0f;
            self->actor.world.pos.z = -1200.0f;
        }

        if (self->direction == GOHT_DIRECTION_CLOCKWISE) {
            direction = -1.0f;
            self->actor.shape.rot.y -= 0x4000;
        } else {
            direction = 1.0f;
        }

        self->baseRotY = self->actor.shape.rot.y + (self->direction * 0x6000);
        self->actor.world.rot.y = self->actor.shape.rot.y;
        self->actor.world.pos.x += direction * 300.0f * Math_CosS(self->actor.shape.rot.y);
        self->actor.world.pos.z -= direction * 300.0f * Math_SinS(self->actor.shape.rot.y);
        self->actor.world.pos.y += 500.0f;
        self->actor.world.pos.y = FUN_004c0d6c(&play->colCtx, &self->actor.floorPoly, &self->actor.world.pos);
        self->lightningHitSomething = false;
    }

    self->chargingLightningTranslateZ = -100.0f;
    self->frontHalfRotZ = 0x700;
    self->timer = 225;
    self->actionFunc = BossHakugin_Wait;
}

void BossHakugin_SpawnSteam(BossHakugin* self, PlayState* play, s32 steamFollowsMeltingIce) {
    Vec3f velocity;
    Vec3f pos;

    if (steamFollowsMeltingIce) {
        velocity.y = (self->timer - 45) * (1 / 105.0f);
    } else {
        velocity.y = 0.1f;
    }

    velocity.x = Rand_CenteredFloat(2.0f) * velocity.y;
    velocity.z = Rand_CenteredFloat(2.0f) * velocity.y;

    pos.x = ((velocity.x >= 0.0f ? 1.0f : -1.0f) * (Rand_ZeroFloat(20.0f) + 5.0f) * 4.0f) + self->iceCollider.dim.pos.x;
    pos.z = ((velocity.z >= 0.0f ? 1.0f : -1.0f) * (Rand_ZeroFloat(20.0f) + 5.0f) * 4.0f) + self->iceCollider.dim.pos.z;

    if (steamFollowsMeltingIce) {
        pos.y = self->iceCollider.dim.pos.y + (self->iceCollider.dim.height * velocity.y);
    } else {
        pos.y = (Rand_ZeroFloat(self->iceCollider.dim.height) * 0.8f) + self->iceCollider.dim.pos.y;
    }

    velocity.y += 0.8f;
    EffectSsIceSmoke_Spawn(play, &pos, &velocity, &gZeroVec3f, 600);
}

static s32 BossHakugin_Vec3fNormalize(Vec3f* vec) {
    f32 magnitude = Math3D_Vec3fMagnitude(vec);

    if (magnitude < 0.0001f) {
        return false;
    }

    Math_Vec3f_Scale(vec, 1.0f / magnitude);
    return true;
}

void BossHakugin_UpdateSubCam(BossHakugin* self, PlayState* play, f32 posStep, s16 angleStep) {
    Camera* subCam = Play_GetCamera(play, self->subCamId);
    Vec3f diff;
    Vec3f targetDiff;

    Math_Vec3f_Diff(&subCam->at, &subCam->eye, &diff);
    Math_Vec3f_StepTo(&subCam->eye, &self->subCamEye, posStep);

    if (BossHakugin_Vec3fNormalize(&diff)) {
        targetDiff.x = Math_CosS(self->subCamRot.x) * Math_SinS(self->subCamRot.y);
        targetDiff.y = Math_SinS(self->subCamRot.x);
        targetDiff.z = Math_CosS(self->subCamRot.x) * Math_CosS(self->subCamRot.y);
        BossHakugin_StepVector(&diff, &targetDiff, BINANG_TO_RAD(angleStep), 1.0f);
    }

    subCam->at.x = subCam->eye.x + ((50.0f * diff.x) * 2.0f / 3.0f);
    subCam->at.y = subCam->eye.y + ((50.0f * diff.y) * 2.0f / 3.0f);
    subCam->at.z = subCam->eye.z + ((50.0f * diff.z) * 2.0f / 3.0f);
    Play_SetCameraAtEye(play, self->subCamId, &subCam->at, &subCam->eye);
}

void BossHakugin_DrawCrushingRocks(Actor* thisx, PlayState* play) {
    BossHakugin* self = (BossHakugin*)thisx;
    s32 i;
    GohtRockEffect* crushingRock;

    for (i = 0; i < GOHT_CRUSHING_ROCK_COUNT; i++) {
        MtxF mtx;

        crushingRock = &self->rockEffects[i];

        FUN_001f0738(&mtx, crushingRock->pos, &crushingRock->rot);
        Mtx_Scale(&mtx, crushingRock->scale * crushingRock->unk_28 * 6.0f,
                  crushingRock->scale * crushingRock->unk_28 * 6.0f, crushingRock->scale * crushingRock->unk_28 * 6.0f);

        FUN_001fe898(crushingRock->unk_2C, &mtx);
        FUN_0020a898(crushingRock->unk_2C, 0);
    }

    FUN_002c0f84(self, play);
}
}
