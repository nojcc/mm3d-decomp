/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hakurock/z_en_hakurock.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the play argument MM3D's
 * EnHakurock_SpawnEffect also takes. EnHakurock_Stalactite_SetupStuckInGround is static: MM3D inlines it into
 * EnHakurock_Stalactite_Fall, which also breaks a stalactite that bounces off the player (MM3D only). MM3D sets the
 * stuck stalactite's timer after its position.
 * EnHakurock_Boulder_Move turns the boulder by MM3D's steps a frame, 0x4AB, 0x600 and 0x755 where mm's are
 * 0x700, 0x900 and 0xB00 (20 to 30 frames a second). EnHakurock_AddRockEffect takes three arguments mm's does not, sets
 * MM3D's unk_28 from arg4 (x3 for stalactites; x10 for a stuck stalactite's boulder effect, x50 for the others) and
 * ends by passing the effect, arg3 and arg5 to FUN_00513d28; Goht has 90 rock effects (mm's 180) and they last 60
 * frames (mm's 40). Its velocity's pitch, yaw and length are locals where mm fills a VecGeo, and its position offsets
 * multiply the velocity by the random factor where mm multiplies the factor by the velocity. */
#include "game/actors/En_Hakurock/z_en_hakurock.h"

extern "C" {

void EnHakurock_LargeStalactite_Wait(EnHakurock* self, PlayState* play) {
    if (EN_HAKUROCK_GET_TYPE(&self->actor) == EN_HAKUROCK_TYPE_NONE) {
        EnHakurock_SpawnEffect(self, EN_HAKUROCK_EFFECT_TYPE_STALACTITE_DESTROYED, play);
        EnHakurock_SetupWaitForSignal(self);
    }
}

static void EnHakurock_Stalactite_SetupStuckInGround(EnHakurock* self) {
    self->actor.params = EN_HAKUROCK_TYPE_STUCK_STALACTITE;
    self->actor.shape.shadowScale = 0.0f;
    self->actor.world.pos.y += 4.0f;
    self->timer = 15;
    self->actionFunc = EnHakurock_Stalactite_StuckInGround;
}

void EnHakurock_Stalactite_Fall(EnHakurock* self, PlayState* play) {
    if ((self->collider.base.ocFlags1 & OC1_HIT) && (self->collider.base.oc == self->actor.parent)) {
        EnHakurock_SpawnEffect(self, EN_HAKUROCK_EFFECT_TYPE_FALLING_STALACTITE_DESTROYED, play);
        EnHakurock_SetupWaitForSignal(self);
    } else if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        EnHakurock_SpawnEffect(self, EN_HAKUROCK_EFFECT_TYPE_STALACTITE_STUCK, play);
        Actor_PlaySfx(&self->actor, NA_SE_EV_OBJECT_STICK);
        EnHakurock_Stalactite_SetupStuckInGround(self);
    }

    Player* player = GET_PLAYER(play);

    if ((self->collider.base.ocFlags1 & OC1_HIT) && (self->collider.base.oc == &player->actor) &&
        (self->collider.base.atFlags & AT_BOUNCED)) {
        EnHakurock_SpawnEffect(self, EN_HAKUROCK_EFFECT_TYPE_FALLING_STALACTITE_DESTROYED, play);
        EnHakurock_SetupWaitForSignal(self);
    }
}

void EnHakurock_Boulder_Move(EnHakurock* self, PlayState* play) {
    if (self->timer > 0) {
        self->timer--;
    }

    self->actor.shape.rot.x += 0x4AB;
    self->actor.shape.rot.y += 0x600;
    self->actor.shape.rot.z += 0x755;

    if ((self->collider.base.atFlags & AT_HIT) || ((self->timer == 0) && (self->collider.base.ocFlags1 & OC1_HIT)) ||
        ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) && (self->actor.velocity.y < 0.0f))) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_ROCK_BROKEN);
        EnHakurock_SpawnEffect(self, EN_HAKUROCK_EFFECT_TYPE_BOULDER_DESTROYED, play);
        EnHakurock_SetupWaitForSignal(self);
    }
}

void EnHakurock_AddRockEffect(BossHakugin* parent, Vec3f* pos, s32 type, s32 arg3, f32 arg4, s32 arg5) {
    s32 i;

    for (i = 0; i < GOHT_ROCK_EFFECT_COUNT; i++) {
        GohtRockEffect* rockEffect = &parent->rockEffects[i];

        if (rockEffect->timer < 0) {
            s16 pitch;
            s16 yaw;
            f32 r;

            Math_Vec3f_Copy(&rockEffect->pos, pos);

            pitch = Rand_S16Offset(0x1000, 0x3000);
            yaw = Rand_Next() >> 0x10;
            r = Rand_ZeroFloat(5.0f) + 10.0f;
            rockEffect->velocity.x = r * Math_CosS(pitch) * Math_SinS(yaw);
            rockEffect->velocity.y = r * Math_SinS(pitch);
            rockEffect->velocity.z = r * Math_CosS(pitch) * Math_CosS(yaw);

            if ((type == EN_HAKUROCK_EFFECT_TYPE_FALLING_STALACTITE_DESTROYED) ||
                (type == EN_HAKUROCK_EFFECT_TYPE_STALACTITE_DESTROYED)) {
                rockEffect->scale = ((Rand_ZeroFloat(5.0f) + 25.0f) * 0.0012f);
                rockEffect->pos.x = pos->x + (rockEffect->velocity.x * (Rand_ZeroFloat(2.0f) + 9.0f));
                rockEffect->pos.y = pos->y + (rockEffect->velocity.y * (Rand_ZeroFloat(2.0f) + 3.0f));
                rockEffect->pos.z = pos->z + (rockEffect->velocity.z * (Rand_ZeroFloat(2.0f) + 9.0f));
                rockEffect->type = GOHT_ROCK_EFFECT_TYPE_STALACTITE;
                rockEffect->unk_28 = arg4 * 3.0f;
            } else {
                rockEffect->scale = ((Rand_ZeroFloat(5.0f) + 18.0f) * 0.0001f);
                rockEffect->pos.x = pos->x + (rockEffect->velocity.x * (Rand_ZeroFloat(2.0f) + 3.0f));
                rockEffect->pos.y = pos->y + (rockEffect->velocity.y * (Rand_ZeroFloat(3.0f) + 1.0f));
                rockEffect->pos.z = pos->z + (rockEffect->velocity.z * (Rand_ZeroFloat(2.0f) + 3.0f));
                rockEffect->type = GOHT_ROCK_EFFECT_TYPE_BOULDER;
                if (type == EN_HAKUROCK_EFFECT_TYPE_STALACTITE_STUCK) {
                    rockEffect->unk_28 = arg4 * 10.0f;
                } else {
                    rockEffect->unk_28 = arg4 * 50.0f;
                }
            }

            rockEffect->rot.x = (s32)Rand_Next() >> 0x10;
            rockEffect->rot.y = (s32)Rand_Next() >> 0x10;
            rockEffect->rot.z = (s32)Rand_Next() >> 0x10;
            rockEffect->timer = 60;
            FUN_00513d28(parent, rockEffect, arg3, arg5);
            return;
        }
    }
}

// 0x4E21B4: MM3D's; EnHakurock_WaitForSignal sets it. Draws the model with a copy of the actor's matrix, raised by the
// collider's radius for type 6.
void FUN_004e21b4(Actor* thisx, PlayState* play) {
    EnHakurock* self = (EnHakurock*)thisx;
    MtxF mtx;

    FUN_001fe8a0(&mtx, &self->actor.modelMtx);
    if (EN_HAKUROCK_GET_TYPE(&self->actor) == 6) {
        mtx.mf[1][3] += self->collider.dim.radius;
    }
    FUN_001fe898(self->model, &mtx);
    FUN_0020a898(self->model, 0);
}
}
