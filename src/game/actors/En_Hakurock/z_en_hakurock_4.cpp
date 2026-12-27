/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Hakurock/z_en_hakurock.c.
 * EnHakurock_Stalactite_StuckInGround. `this` is `self`. MM3D's: the shake is at 30 frames a second, % 3 and M_PIf / 30
 * where mm has % 2 and M_PIf / 20 (0x37D2D0 to 0x37D2FC); floorHeight is copied through a core register, CopyF32
 * (0x37D2EC); the player's velocity.y is set last (0x37D3B8), mm's before yaw; EnHakurock_SpawnEffect takes play; and
 * the stalactite can be hit and broken (0x37D410 to 0x37D4F8), which mm's can't. Its collider is updated here
 * (0x37D4DC), which mm does in EnHakurock_Update. */
#include "game/actors/En_Hakurock/z_en_hakurock.h"

extern "C" {

void EnHakurock_Stalactite_StuckInGround(EnHakurock* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->timer > 0) {
        self->timer--;
        if ((self->timer % 3) == 0) {
            self->actor.world.pos.y = (Math_SinF(self->timer * (M_PIf / 30)) * 4.0f) + self->actor.floorHeight;
        } else {
            CopyF32(&self->actor.world.pos.y, &self->actor.floorHeight);
        }
    }

    if (self->collider.base.ocFlags1 & OC1_HIT) {
        if ((self->collider.base.oc == self->actor.parent) ||
            ((self->collider.base.oc->id == ACTOR_EN_HAKUROCK) &&
             (EN_HAKUROCK_GET_TYPE(self->collider.base.oc) == EN_HAKUROCK_TYPE_FALLING_STALACTITE))) {
            EnHakurock_SpawnEffect(self, EN_HAKUROCK_EFFECT_TYPE_STALACTITE_DESTROYED, play);
            EnHakurock_SetupWaitForSignal(self);
        } else if ((&player->actor == self->collider.base.oc) &&
                   (player->stateFlags3 & (PLAYER_STATE3_1000 | PLAYER_STATE3_80000)) && (player->speedXZ > 8.0f)) {
            player->unk_B08 = player->speedXZ = -5.0f;
            player->unk_B0C += player->speedXZ * 0.05f;
            player->yaw = player->actor.world.rot.y;
            player->actor.home.rot.y = player->actor.world.rot.y;
            player->actor.shape.rot.y = player->actor.world.rot.y;
            player->unk_B8C = 4;
            player->actor.velocity.y = 5.0f;
        }
    } else if ((self->actor.xzDistToPlayer > 1000.0f) && (self->actor.projectedPos.z < 0.0f)) {
        EnHakurock_SetupWaitForSignal(self);
    }

    if (self->collider.base.acFlags & AC_HIT) {
        if ((self->actor.colChkInfo.damageEffect == 15) ||
            ((self->actor.colChkInfo.damageEffect == 14) && (self->unk_25A == 0))) {
            self->unk_258--;
            if (self->unk_258 <= 0) {
                Actor_PlaySfx(&self->actor, NA_SE_EV_ROCK_BROKEN);
                EnHakurock_SpawnEffect(self, EN_HAKUROCK_EFFECT_TYPE_STALACTITE_DESTROYED, play);
                EnHakurock_SetupWaitForSignal(self);
            } else {
                self->unk_25A = 30;
            }
        } else if (self->actor.colChkInfo.damageEffect == 13) {
            self->unk_258 = 0;
            Actor_PlaySfx(&self->actor, NA_SE_EV_ROCK_BROKEN);
            EnHakurock_SpawnEffect(self, EN_HAKUROCK_EFFECT_TYPE_STALACTITE_DESTROYED, play);
            EnHakurock_SetupWaitForSignal(self);
        }
    }

    if (self->unk_25A != 0) {
        self->collider.base.acFlags &= ~AC_HIT;
        self->unk_25A--;
    } else {
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }

    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}
}
