/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_player_actor/z_player.c: the player's functions that are placed so far. MM3D's player code
 * is in the main image, not an overlay. MM3D's differences:
 * - Player_AnimSfx_PlayVoice: the sound id is a word and so is the age properties' voice offset; the Scents mask's
 *   offset is written as its value (0xE0, mm's SFX_VOICE_BANK_SIZE * 7).
 * - Player_GetIdleAnim: animations are indices (0x1A6 cl_msbowait, 0x2CF pz_wait, 0x339 pg_wait); D_0068E024 is
 *   mm's D_8085BE84 (one row of six per animation group). Grezzo tests the Scents mask first, adds a row (44) when
 *   FUN_0022db94 holds, and keeps the wait row for model type 3 in any form.
 * - Player_GetMovementSpeedAndYaw: unchanged; FUN_0022b1f8 is mm's Player_CalcSpeedAndYawFromControlStick and
 *   FUN_0022b62c its Player_FriendlyLockOnOrParallel.
 * - Player_UpdateHostileLockOn: Grezzo adds a Giant's Mask test; the focus actor is read into a local first, as the
 *   game reads it before the mask test.
 * - func_8083249C (with func_80832444 inlined): the cutscene id is unk_11DCE, tested `>= 0` for mm's `> CS_ID_NONE`.
 * - func_80833728: for the player category Grezzo also gives meleeWeaponQuads[index + 2] the damage flags and
 *   atElemFlags, and the three spheres of unk_CEC the atElemFlags, damage flags and damage, in a loop. */
#include "global.h"

extern "C" {

extern s32 D_0068E024[][PLAYER_ANIMTYPE_MAX];
s32 FUN_0022db94(Player* self);
s32 FUN_0022b1f8(PlayState* play, Player* self, f32* outSpeedTarget, s16* outYawTarget, f32 speedMode);

void Player_AnimSfx_PlayVoice(Player* self, u32 sfxId) {
    s32 sfxOffset;

    if (self->currentMask == PLAYER_MASK_GIANT) {
        FUN_001d8aec(&self->actor.world.pos, sfxId);
    } else if (self->actor.id == ACTOR_PLAYER) {
        if (self->currentMask == PLAYER_MASK_SCENTS) {
            sfxOffset = 0xE0;
        } else {
            sfxOffset = self->ageProperties->voiceSfxIdOffset;
        }
        Player_PlaySfx(self, sfxOffset + sfxId);
    }
}

s32 Player_GetIdleAnim(Player* self) {
    if (self->currentMask == PLAYER_MASK_SCENTS) {
        return 0x1A6;
    }
    if (FUN_0022db94(self)) {
        return D_0068E024[44][self->modelAnimType];
    }
    if (self->modelAnimType != 3) {
        if ((self->transformation == PLAYER_FORM_ZORA) || (self->actor.id != ACTOR_PLAYER)) {
            return 0x2CF;
        }
        if (self->transformation == PLAYER_FORM_GORON) {
            return 0x339;
        }
    }
    return D_0068E024[0][self->modelAnimType];
}

s32 Player_GetMovementSpeedAndYaw(Player* self, f32* outSpeedTarget, s16* outYawTarget, f32 speedMode,
                                  PlayState* play) {
    if (!FUN_0022b1f8(play, self, outSpeedTarget, outYawTarget, speedMode)) {
        *outYawTarget = self->actor.shape.rot.y;

        if (self->focusActor != NULL) {
            if ((play->actorCtx.reticleSpinCounter != 0) && !(self->stateFlags2 & PLAYER_STATE2_40)) {
                *outYawTarget = Math_Vec3f_Yaw(&self->actor.world.pos, &self->focusActor->focus.pos);
            }
        } else if (FUN_0022b62c(self)) {
            *outYawTarget = self->parallelYaw;
        }

        return false;
    }

    *outYawTarget += Camera_GetInputDirYaw(GET_ACTIVE_CAM(play));
    return true;
}

s32 Player_UpdateHostileLockOn(Player* self) {
    Actor* focusActor = self->focusActor;

    if ((self->currentMask != PLAYER_MASK_GIANT) && (focusActor != NULL) &&
        CHECK_FLAG_ALL(focusActor->flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE)) {
        self->stateFlags3 |= PLAYER_STATE3_HOSTILE_LOCK_ON;
        return true;
    }

    if (self->stateFlags3 & PLAYER_STATE3_HOSTILE_LOCK_ON) {
        self->stateFlags3 &= ~PLAYER_STATE3_HOSTILE_LOCK_ON;

        if (self->speedXZ == 0.0f) {
            self->yaw = self->actor.shape.rot.y;
        }
    }

    return false;
}

static bool func_80832444(Player* self) {
    if (self->unk_11DCE >= 0) {
        if (!CutsceneManager_IsNext(self->unk_11DCE, 0)) {
            CutsceneManager_Queue(self->unk_11DCE, 0);
            return false;
        }

        CutsceneManager_Start(self->unk_11DCE, &self->actor);
    }
    return true;
}

bool func_8083249C(Player* self) {
    if ((self->unk_11DCE >= 0) && (CutsceneManager_GetCurrentCsId() != self->unk_11DCE)) {
        return func_80832444(self);
    }
    return true;
}

void func_80833728(Player* self, s32 index, u32 dmgFlags, s32 damage) {
    s32 i;

    self->meleeWeaponQuads[index].elem.atDmgInfo.dmgFlags = dmgFlags;
    self->meleeWeaponQuads[index].elem.atDmgInfo.damage = damage;

    if (dmgFlags == DMG_DEKU_STICK) {
        self->meleeWeaponQuads[index].elem.atElemFlags = (ATELEM_ON | ATELEM_NEAREST | ATELEM_SFX_WOOD);
    } else {
        self->meleeWeaponQuads[index].elem.atElemFlags = (ATELEM_ON | ATELEM_NEAREST);
    }

    if (self->actor.category == ACTORCAT_PLAYER) {
        self->meleeWeaponQuads[index + 2].elem.atDmgInfo.dmgFlags = dmgFlags;
        if (dmgFlags == DMG_DEKU_STICK) {
            self->meleeWeaponQuads[index + 2].elem.atElemFlags = (ATELEM_ON | ATELEM_NEAREST | ATELEM_SFX_WOOD);
        } else {
            self->meleeWeaponQuads[index + 2].elem.atElemFlags = (ATELEM_ON | ATELEM_NEAREST);
        }
        for (i = 0; i < 3; i++) {
            if (dmgFlags == DMG_DEKU_STICK) {
                self->unk_CEC.elements[i].base.atElemFlags = (ATELEM_ON | ATELEM_NEAREST | ATELEM_SFX_WOOD);
            } else {
                self->unk_CEC.elements[i].base.atElemFlags = (ATELEM_ON | ATELEM_NEAREST);
            }
            self->unk_CEC.elements[i].base.atDmgInfo.dmgFlags = dmgFlags;
            self->unk_CEC.elements[i].base.atDmgInfo.damage = damage;
        }
    }
}

#ifdef NON_MATCHING
static s32 PlayerAnimation_Update(PlayState* play, SkelAnime* skelAnime) {
    return skelAnime->vfunc_20(play);
}

// The game loads the skeleton's vtable from self+0x334 and computes &skelAnime again for the call; armcc loads it
// with a writeback (ldr r2, [r0, #0x334]!). The skeleton update with play is mm's PlayerAnimation_Update.
void FUN_0023bd34(Player* self, PlayState* play) {
    if (PlayerAnimation_Update(play, &self->skelAnime) && (self->unk_B28 == 0)) {
        FUN_001de070(self, play);
    }
}
#endif
}
