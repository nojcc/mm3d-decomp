/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Maruta/z_en_maruta.c.
 * EnMaruta_Update, with UpdateCollider, IsHittable, BottomHalfSittingOnFloor and CheckShouldFlatten inlined.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. MM3D calls FUN_00512adc
 * after a sword hit and sets the log's yaw toward the player for a cut that is not horizontal. */
#include "game/actors/En_Maruta/z_en_maruta.h"
#include "game/actors/En_Kendo_Js/z_en_kendo_js.h"

#define ENMARUTA_SHAPE_VERTICAL_CUT_LEFT_HALF 5
#define ENMARUTA_SHAPE_HORIZONTAL_CUT_BOTTOM_HALF 7
#define ENMARUTA_SHAPE_HORIZONTAL_CUT_TOP_HALF 8

extern s32 sShapesAfterMeleeWeaponAnimations[]; // 0x67CA54

extern "C" {

static s32 EnMaruta_Update_IsHittable(EnMaruta* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 yawDiff = BINANG_SUB(self->actor.yawTowardsPlayer, 0x8000);

    yawDiff = BINANG_SUB(yawDiff, player->actor.shape.rot.y);
    if ((ABS_ALT(yawDiff) < 0x1555) ||
        ((player->meleeWeaponState != 0) && ((player->meleeWeaponAnimation == PLAYER_MWA_RIGHT_SLASH_1H) ||
                                             (player->meleeWeaponAnimation == PLAYER_MWA_RIGHT_COMBO_1H) ||
                                             (player->meleeWeaponAnimation == PLAYER_MWA_SPIN_ATTACK_1H) ||
                                             (player->meleeWeaponAnimation == PLAYER_MWA_BIG_SPIN_1H)))) {
        return true;
    }
    return false;
}

static void EnMaruta_Update_BottomHalf(EnMaruta* self) {
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    if (self->actionFunc != EnMaruta_RetractWhole) {
        self->timer = 0;
        self->actor.gravity = -2.0f;
        self->actionFunc = EnMaruta_RetractAfterCut;
    }
}

static void EnMaruta_Update_Collider(EnMaruta* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if ((self->actionFunc == EnMaruta_InPositionWhole) || (self->actionFunc == EnMaruta_RiseThroughFloor) ||
        (self->actionFunc == EnMaruta_RetractAfterCut) || (self->actionFunc == EnMaruta_Flatten) ||
        ((self->actionFunc == EnMaruta_RetractWhole) &&
         !(self->actor.world.pos.y < (self->actor.floorHeight - 20.0f)))) {
        if ((self->collider.base.acFlags & AC_HIT) && (self->actionFunc == EnMaruta_InPositionWhole)) {
            self->collider.base.acFlags &= ~AC_HIT;
            Actor_PlaySfx(&self->actor, NA_SE_IT_SWORD_STRIKE);
            FUN_00512adc(play, &self->collider.elem, 0);

            if (sShapesAfterMeleeWeaponAnimations[player->meleeWeaponAnimation] != 0) {
                s32 spawnParams = sShapesAfterMeleeWeaponAnimations[player->meleeWeaponAnimation] + 1;

                spawnParams = (spawnParams << 8) & 0xFF00;
                self->shape = sShapesAfterMeleeWeaponAnimations[player->meleeWeaponAnimation];
                if ((self->shape != ENMARUTA_SHAPE_HORIZONTAL_CUT_BOTTOM_HALF) &&
                    (self->shape != ENMARUTA_SHAPE_HORIZONTAL_CUT_TOP_HALF)) {
                    self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
                }
                Actor_SpawnAsChild(&play->actorCtx, &self->actor, play, ACTOR_EN_MARUTA, self->actor.world.pos.x,
                                   self->actor.world.pos.y, self->actor.world.pos.z, 0, self->actor.shape.rot.y, 0,
                                   spawnParams);
                self->actor.world.rot.y = self->actor.shape.rot.y;
                if ((self->shape == ENMARUTA_SHAPE_VERTICAL_CUT_LEFT_HALF) ||
                    ((self->shape == ENMARUTA_SHAPE_HORIZONTAL_CUT_BOTTOM_HALF) &&
                     (player->meleeWeaponAnimation == PLAYER_MWA_STAB_1H))) {
                    EnMaruta_SetupRecoilAfterCut(self, play);
                } else {
                    EnMaruta_Update_BottomHalf(self);
                }

                if ((self->actor.parent != NULL) && (self->actor.parent->id == ACTOR_EN_KENDO_JS)) {
                    EnKendoJs* kendoJs = (EnKendoJs*)self->actor.parent;

                    kendoJs->isSlashingLog = true;
                    kendoJs->numLogs--;
                }
                return;
            }
        }

        Collider_UpdateCylinder(&self->actor, &self->collider);
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);

        if (EnMaruta_Update_IsHittable(self, play) && (self->actionFunc == EnMaruta_InPositionWhole)) {
            CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
        }
    }
}

static void EnMaruta_Update_CheckFlatten(EnMaruta* self) {
    if ((self->actionFunc != EnMaruta_Flatten) && (self->actor.colChkInfo.health == 0)) {
        self->actionFunc = EnMaruta_Flatten;
    }
}

#ifdef NON_MATCHING
// 3 off, the game's length. The prologue writes mov r5, r1 before mov r4, r0; the game writes self first.
// The floor test branches with blt where the game uses bcc. The vcmp before it matches.
void EnMaruta_Update(Actor* thisx, PlayState* play) {
    EnMaruta* self = (EnMaruta*)thisx;

    self->actionFunc(self, play);
    EnMaruta_Update_Collider(self, play);
    EnMaruta_Update_CheckFlatten(self);
}
#endif
}
