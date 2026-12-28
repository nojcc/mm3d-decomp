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
 * - Player_UpdateHostileLockOn: Grezzo adds a Giant's Mask test; the game reads the focus
 *   actor before that test.
 * - func_8083249C (with func_80832444 inlined): the cutscene id is unk_11DCE, tested `>= 0` for mm's `> CS_ID_NONE`.
 * - func_80833728: for the player category Grezzo also gives meleeWeaponQuads[index + 2] the damage flags and
 *   atElemFlags, and the three spheres of unk_CEC the atElemFlags, damage flags and damage, in a loop.
 * - Player_CsAction_34: the animation is the index 0xD9, played by FUN_0022c284. */
#include "global.h"
#include "z3Dregs.h"

extern "C" {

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

#ifdef NON_MATCHING
// 12 words off. It matches with the focus actor held in a local that mm does not have, which is steering (CONTRIBUTING
// section 6).
s32 Player_UpdateHostileLockOn(Player* self) {
    if ((self->currentMask != PLAYER_MASK_GIANT) && (self->focusActor != NULL) &&
        CHECK_FLAG_ALL(self->focusActor->flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE)) {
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
#endif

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

static s32 Player_DecelerateToZero(Player* self) {
    return Math_StepToF(&self->speedXZ, 0.0f, R_DECELERATE_RATE / 100.0f);
}

void Player_CsAction_34(PlayState* play, Player* self, CsCmdActorCue* cue) {
    if (PlayerAnimation_Update(play, &self->skelAnime) && (self->av2.actionVar2 == 0) &&
        (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        FUN_0022c284(play, self, 0xD9);
        self->av2.actionVar2 = 1;
    }
    if (self->av2.actionVar2 != 0) {
        Player_DecelerateToZero(self);
    }
}
}
