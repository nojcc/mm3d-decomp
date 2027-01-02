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
 * - Player_CsAction_34: the animation is the index 0xD9, played by FUN_0022c284.
 * - Player_InflictDamage (with func_808339D4 inlined): the Giant's Mask halves the damage (0x20F7CC), where mm quarters
 *   it; FUN_0021e314 is mm's Health_ChangeBy.
 * - Player_SetupTurnInPlace: in the Giant's Mask the walk group's animation plays (0x22A47C), where mm plays the
 *   45_turn group's for every mask, and skelAnime.unk_89 is cleared after the change (0x22A4A0). FUN_00228a98 is where
 *   mm has Player_Action_TurnInPlace. PlayerAnimation_Change is the skeleton's virtual change.
 * - Player_UpperAction_5: animations are indices; FUN_001f15a0 is mm's Player_SetUpperAction, FUN_00228f54 stands for
 *   PlayerAnimation_PlayLoop, and D_0068F854 is mm's sItemActionUpdateFuncs.
 * - Player_Action_ExitGrotto: unchanged; FUN_001ef444 is where mm has func_80833AA0.
 * - Player_StartMode_Telescope: the frame counts are 30, 3 and 30 (mm's 20, 2 and 20; 20 fps to 30 fps), scene 0x73
 *   shares the first branch (0x3EFF08), and it also calls FUN_001e4388 and FUN_001e4518 with (0, 0.0f) and clears
 *   unk_11E00 (0x3EFF58-0x3EFF6C). FUN_002218c8 is the telescope's update.
 * - Player_Action_StartWarpSongArrive: the delay is 60 frames (mm's 40, scaled for 30 fps, 0x4919C4) and
 *   Actor_Spawn takes MM3D's extra argument, 1. FUN_00417334 is mm's Player_Action_WaitForCutscene and
 *   FUN_001d2ec8 its Player_SetAction. Demo_Kankyo is actor 0x3A in MM3D.
 * - FUN_0020d7fc (mm's Player_Action_55): unchanged.
 * - Player_UpperAction_4 (with func_80830A58 inlined): the last frame comes from FUN_00224424 with the skeleton
 *   (0x2204D0), mm's Animation_GetLastFrame; FUN_00200c00 is mm's Player_UpperAction_3.
 * - FUN_00220710 (like mm's EffectSsFireTail_SpawnFlameOnPlayer): one more argument, unused, and the body part comes
 *   from FUN_0022323c.
 * - Player_Action_20: the interrupt's result is compared with 0 (0x224674), where mm tests
 *   PLAYER_INTERRUPT_MOVE.
 * - FUN_00226238 (mm's Player_Action_61): the speed step is 1.6f (mm's 0.4f), and the play speed is set to 1.0f
 *   (0x226264).
 * - Player_Action_27: the invincibility time is 30 (mm's 20, 0x22FFF0), and FUN_002395a0 and FUN_00220014 take one more
 *   argument (0x22FFF4, 0x23002C).
 * - Player_CsAction_9: it passes the morph frames, -6.0f.
 * - FUN_0023ac3c (mm's Player_Action_85): it also ends when the animation finishes (0x23ACA8); the frame comes from
 *   FUN_0022dd30 (0x23AC98).
 * - Player_CsAction_2 (called through the cutscene tables, 0x69036C and 0x6903D4): unchanged; FUN_001f01f4
 *   is called where mm calls func_80847880, and FUN_0040e820 where it calls func_80859300.
 * FUN_00234cd8 (0x234CD8) is the action FUN_0022f83c sets: when the animation ends, it goes back to FUN_0022f83c or on
 * to FUN_001fc924, with the form's animation from D_0068F20C. It is written from the game's code.
 * FUN_0041a2dc (0x41A2DC) is where mm has Player_StartMode_KnockedOver: FUN_002395a0 (mm's func_80833B18) takes one
 * more argument, and then the sounds 0x1000801 plus the age's voice offset (0x41A314-0x41A328) and 0x1000040
 * (0x41A330-0x41A338) are stopped.
 * FUN_004de99c (0x4DE99C) is where mm has Player_CsAnim_PlayOnceSlowMorphAdjustedReset: its helper, with an
 * animation index.
 * FUN_0046aebc (0x46AEBC), in D_0068FE10, does mm's func_8085929C while func_801242B4 is true (mm's tests are inside
 * the cue's own function), also clearing a look flag (0x46AF14-0x46AF1C), and otherwise what mm's
 * Player_CsAnimHelper_PlayOnceSlowMorphAdjustedReset does, with the animation 113.
 * FUN_0048bbf0 (0x48BBF0), entry 22 of D_00690330: mm's Player_CsAction_19, unchanged; FUN_00507e14 is mm's
 *   Player_CsAnim_PlayLoopNormalAdjustedOnceFinished, with an animation index. The two colours (0x68D7C0, 0x68D7C4) are
 *   the function's statics here: the game reaches the second from the first's address (0x48BCC8).
 * Player_StartMode_D (entry 13 of the start modes' table at 0x6909B8): unchanged; FUN_00494680 is where mm calls
 *   func_8083A878.
 * FUN_004ac530 (mm's Player_CsAction_40, entry 102 of D_0068FE10, at 0x690140): it does not clear
 * PLAYER_STATE2_1000000, and it clears unk_89 (0x4AC5A0). The object is 0x215, where mm passes OBJECT_GI_RESERVE_C_01.
 */
#include "global.h"
#include "z_player_lib.h"
#include "z3Dregs.h"

extern "C" {

s32 FUN_0022b1f8(PlayState* play, Player* self, f32* outSpeedTarget, s16* outYawTarget, f32 speedMode);

// mm's PlayerAnimation_Change: here the skeleton's virtual change.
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

static s32 func_808339D4(PlayState* play, Player* self, s32 damage) {
    if ((self->invincibilityTimer != 0) || (self->stateFlags3 & PLAYER_STATE3_400000) ||
        (self->actor.id != ACTOR_PLAYER)) {
        return 1;
    }

    if (self->actor.category != ACTORCAT_PLAYER) {
        self->actor.colChkInfo.damage = -damage;
        return Actor_ApplyDamage(&self->actor);
    }

    if (self->currentMask == PLAYER_MASK_GIANT) {
        damage >>= 1;
    }

    return FUN_0021e314(play, damage);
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

void Player_StartMode_Telescope(PlayState* play, Player* self) {
    self->actor.update = FUN_002218c8;
    self->actor.draw = NULL;
    if ((play->sceneNum == SCENE_00KEIKOKU) || (play->sceneNum == 0x73)) {
        self->actor.focus.rot.x = 0xBD8;
        self->actor.focus.rot.y = -0x4D74;
        self->av2.actionVar2 = 30;
    } else if (play->sceneNum == SCENE_AYASHIISHOP) {
        self->actor.focus.rot.x = 0x9A6;
        self->actor.focus.rot.y = 0x2102;
        self->av2.actionVar2 = 3;
    } else {
        self->actor.focus.rot.x = 0x9A6;
        self->actor.focus.rot.y = 0x2102;
        self->av2.actionVar2 = 30;
    }
    play->actorCtx.flags |= ACTORCTX_FLAG_TELESCOPE_ON;
    FUN_001e4388(0, 0.0f);
    FUN_001e4518(0, 0.0f);
    self->unk_11E00 = 0;
}

void Player_SetupTurnInPlace(PlayState* play, Player* self, s16 yaw) {
    s32 anim;

    self->yaw = yaw;

    FUN_001d2ec8(play, self, (void*)FUN_00228a98, 1);

    self->turnRate = 0x4B0;
    self->turnRate *= D_0068D59C.waterSpeedFactor;

    anim = D_0068E024[PLAYER_ANIMGROUP_45_turn][self->modelAnimType];
    if (self->currentMask == PLAYER_MASK_GIANT) {
        anim = D_0068E024[PLAYER_ANIMGROUP_walk][self->modelAnimType];
    }
    PlayerAnimation_Change(play, &self->skelAnime, anim, PLAYER_ANIM_NORMAL_SPEED, 0.0f, 0.0f, ANIMMODE_LOOP, -6.0f);
    self->skelAnime.unk_89 = 0;
}

s32 Player_UpperAction_5(Player* self, PlayState* play) {
    D_0068D59C.useHeldItem = D_0068D59C.heldItemButtonIsHeldDown;
    if (D_0068D59C.useHeldItem || PlayerAnimation_Update(play, &self->skelAnimeUpper)) {
        FUN_001f15a0(play, self, D_0068F854[self->heldItemAction]);
        FUN_00228f54(&self->skelAnimeUpper, play, D_0068E024[PLAYER_ANIMGROUP_wait][self->modelAnimType]);
        self->idleType = PLAYER_IDLE_DEFAULT;
        self->upperActionFunc(self, play);
        return false;
    }
    return true;
}

void FUN_00234cd8(Player* self, PlayState* play) {
    if (PlayerAnimation_Update(play, &self->skelAnime)) {
        if ((self->unk_B28 == 6) || (self->unk_B28 == 2)) {
            FUN_001d2ec8(play, self, (void*)FUN_0022f83c, 0);
            self->unk_B28 = 2;
            FUN_00226e64(play, self, D_0068F20C[self->transformation], 0.0f);
        } else {
            FUN_001d2ec8(play, self, (void*)FUN_001fc924, 1);
            FUN_00226e64(play, self, D_0068F20C[self->transformation], 0.0f);
            self->yaw = self->actor.shape.rot.y;
        }
    }
}

void Player_Action_ExitGrotto(Player* self, PlayState* play) {
    self->actor.gravity = -1.0f;

    PlayerAnimation_Update(play, &self->skelAnime);

    if (self->actor.velocity.y < 0.0f) {
        FUN_001ef444(&self->actor, play);
    } else if (self->actor.velocity.y < 6.0f) {
        Math_StepToF(&self->speedXZ, 3.0f, 0.5f);
    }
}

// Returns true if Player's health reaches zero.
s32 Player_InflictDamage(PlayState* play, s32 damage) {
    Player* player = GET_PLAYER(play);

    if ((player->stateFlags2 & PLAYER_STATE2_80) || !Player_InBlockingCsMode(play, player)) {
        if (func_808339D4(play, player, damage) == 0) {
            player->stateFlags2 &= ~PLAYER_STATE2_80;
            return true;
        }
    }

    return false;
}

void Player_Action_StartWarpSongArrive(Player* self, PlayState* play) {
    FUN_001d2ec8(play, self, (void*)FUN_00417334, 0);
    self->av2.csDelayTimer = 60;

    Actor_Spawn(&play->actorCtx, play, ACTOR_DEMO_KANKYO, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0x10, 1);
}

void FUN_0020d7fc(Player* self, PlayState* play) {
    if (!FUN_001e2e88(self, play)) {
        self->stateFlags2 |= PLAYER_STATE2_20;
        FUN_0022ac64(play, self, NULL, self->speedXZ);
        FUN_002112a0(self);

        if (DECR(self->av2.actionVar2) == 0) {
            FUN_00200ab4(play, self);
        }
    }
}

// mm's func_80830A58.
static s32 func_80830A58(PlayState* play, Player* self) {
    FUN_001f15a0(play, self, FUN_00200c00);
    FUN_00211734(play, self);

    if (self->unk_B40 < 0.5f) {
        return D_0068D820[Player_IsHoldingTwoHandedWeapon(self)];
    } else {
        return D_0068D828[Player_IsHoldingTwoHandedWeapon(self)];
    }
}

s32 Player_UpperAction_4(Player* self, PlayState* play) {
    if (PlayerAnimation_Update(play, &self->skelAnimeUpper)) {
        s32 anim;
        f32 endFrame;

        anim = func_80830A58(play, self);
        endFrame = FUN_00224424(&self->skelAnime, anim);
        PlayerAnimation_Change(play, &self->skelAnimeUpper, anim, PLAYER_ANIM_NORMAL_SPEED, endFrame, endFrame,
                               ANIMMODE_ONCE, 0.0f);
    }

    self->stateFlags1 |= PLAYER_STATE1_400000;
    FUN_00230d7c(self);
    return true;
}

#ifdef NON_MATCHING
// 13 words off: the game loads 1.0f and multiplies colorIntensity by 255 before FUN_001fc258 is called.
// mm's EffectSsFireTail_SpawnFlame: MM3D's effect goes to a manager's list.
static inline void EffectSsFireTail_SpawnFlame(PlayState* play, Actor* actor, Vec3f* pos, f32 arg3, s16 bodyPart,
                                               f32 colorIntensity) {
    FUN_00229e0c(FUN_001fc258(), play, actor, &actor->modelMtx, pos, 1, 9, bodyPart, arg3, 1.0f,
                 255.0f * colorIntensity);
}

void FUN_00220710(PlayState* play, f32 scale, s16 bodyPart, f32 colorIntensity, s32 arg4) {
    Player* player = GET_PLAYER(play);

    EffectSsFireTail_SpawnFlame(play, &player->actor, FUN_0022323c(player, bodyPart), scale, bodyPart, colorIntensity);
}
#endif

void Player_Action_20(Player* self, PlayState* play) {
    s32 interruptResult;

    Player_DecelerateToZero(self);

    interruptResult = Player_TryActionInterrupt(play, self, &self->skelAnime, 16.0f);

    if (interruptResult != PLAYER_INTERRUPT_NEW_ACTION) {
        if (PlayerAnimation_Update(play, &self->skelAnime) || (interruptResult > PLAYER_INTERRUPT_NEW_ACTION)) {
            FUN_002265d0(self, play);
        }
    }
}

void FUN_00226238(Player* self, PlayState* play) {
    FUN_002112a0(self);
    Math_StepToF(&self->speedXZ, 0.0f, 1.6f);
    self->skelAnime.unk_3C.playSpeed = 1.0f;

    if (PlayerAnimation_Update(play, &self->skelAnime) && (self->speedXZ < 10.0f)) {
        FUN_00200ab4(play, self);
    }
}

void Player_Action_27(Player* self, PlayState* play) {
    self->stateFlags2 |= PLAYER_STATE2_20;

    if (PlayerAnimation_Update(play, &self->skelAnime)) {
        FUN_00231990(play, self, 0x139);
    }

    Math_StepToF(&self->speedXZ, 0.0f, 0.05f);
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        if (self->fallDistance >= 400) {
            self->actor.colChkInfo.damage = 0x10;
            FUN_002395a0(play, self, 1, 4.0f, 5.0f, self->actor.shape.rot.y, 30, 0);
        } else {
            FUN_00220014(play, self, 4.0f, 1);
        }
    }
}

void Player_CsAction_9(PlayState* play, Player* self, CsCmdActorCue* cue) {
    FUN_00231adc(self, play, -6.0f);
}

// 0x40E804: the body of mm's Player_CsAction_11; FUN_001efa70 is mm's func_80840F90.
void FUN_0040e804(PlayState* play, Player* self, CsCmdActorCue* cue) {
    FUN_001efa70(play, self, cue, 0.0f, 0, 0);
}

// 0x4D0704: the body of mm's Player_CsAction_12; FUN_001efa70 is mm's func_80840F90.
void FUN_004d0704(PlayState* play, Player* self, CsCmdActorCue* cue) {
    self->actor.shape.face = PLAYER_FACE_SMILE;
    FUN_001efa70(play, self, cue, 0.0f, 0, 0);
}

// 0x3B7A34: the body of mm's Player_CsAction_13; FUN_001efa70 is mm's func_80840F90.
void FUN_003b7a34(PlayState* play, Player* self, CsCmdActorCue* cue) {
    FUN_001efa70(play, self, cue, 0.0f, 0, 1);
}

void FUN_0023ac3c(Player* self, PlayState* play) {
    s32 animFinished = PlayerAnimation_Update(play, &self->skelAnime);

    Player_DecelerateToZero(self);

    if ((FUN_0022dd30(&self->skelAnime, 6.0f) >= 0.0f) || animFinished) {
        FUN_002265d0(self, play);
    }
}

void Player_CsAction_2(PlayState* play, Player* self, CsCmdActorCue* cue) {
    if (FUN_001f01f4(play, self)) {
        return;
    }

    if ((self->csAction == PLAYER_CSACTION_20) && (play->csCtx.state == CS_STATE_IDLE)) {
        Player_SetCsActionWithHaltedActors(play, NULL, PLAYER_CSACTION_END);
    } else if (self->stateFlags1 & PLAYER_STATE1_8000000) {
        FUN_0040e820(play, self, 0);
        self->actor.velocity.y = 0.0f;
    } else {
        PlayerAnimation_Update(play, &self->skelAnime);
        if (func_801240DC(self) || (self->stateFlags1 & PLAYER_STATE1_CARRYING_ACTOR)) {
            FUN_001df294(self, play);
        }
    }
}

void Player_StartMode_D(PlayState* play, Player* self) {
    if (FUN_00494680(play, self, 180.0f)) {
        self->av2.actionVar2 = -20;
    }
}

// FUN_0041a2dc (0x41A2DC): where mm has Player_StartMode_KnockedOver. It gives the same knockback, and then stops two
// sounds.
void FUN_0041a2dc(PlayState* play, Player* self) {
    FUN_002395a0(play, self, 1, 2.0f, 2.0f, self->actor.shape.rot.y + 0x8000, 0, 0);
    FUN_001e11e8(self->ageProperties->voiceSfxIdOffset + 0x01000801);
    FUN_001e11e8(0x1000040);
}

// mm's Player_CsAnimHelper_PlayOnceSlowMorphAdjustedReset.
static inline void Player_CsAnimHelper_PlayOnceSlowMorphAdjustedReset(PlayState* play, Player* self, s32 animIndex) {
    FUN_00371f38(self);
    PlayerAnimation_Change(play, &self->skelAnime, animIndex, PLAYER_ANIM_ADJUSTED_SPEED, 0.0f,
                           FUN_00224424(&self->skelAnime, animIndex), ANIMMODE_ONCE, -8.0f);
    SkelAnime_SetUnk89(&self->skelAnime, 0);
    self->speedXZ = 0.0f;
    self->actor.speed = 0.0f;
}

void FUN_004ac530(PlayState* play, Player* self, CsCmdActorCue* cue) {
    FUN_002246a0(self, 0x215);
    Player_CsAnimHelper_PlayOnceSlowMorphAdjustedReset(play, self, 0x10E);
}

// FUN_004de99c (0x4DE99C): where mm has Player_CsAnim_PlayOnceSlowMorphAdjustedReset.
void FUN_004de99c(PlayState* play, Player* self, s32 animIndex) {
    Player_CsAnimHelper_PlayOnceSlowMorphAdjustedReset(play, self, animIndex);
}

// mm's func_8085929C. MM3D's also clears PLAYER_LOOK_80000000, and its animation is the index 0x15F.
static inline void func_8085929C(PlayState* play, Player* self) {
    self->stateFlags1 |= PLAYER_STATE1_8000000;
    self->stateFlags2 |= PLAYER_STATE2_400;
    self->stateFlags1 &= ~(PLAYER_STATE1_40000 | PLAYER_STATE1_80000);
    self->lookFlags &= ~PLAYER_LOOK_80000000;
    FUN_00231990(play, self, 0x15F);
    self->speedXZ = 0.0f;
}

// FUN_0046aebc (0x46AEBC).
void FUN_0046aebc(PlayState* play, Player* self, CsCmdActorCue* cue) {
    if (func_801242B4(self)) {
        func_8085929C(play, self);
    } else {
        Player_CsAnimHelper_PlayOnceSlowMorphAdjustedReset(play, self, 113);
    }
}

// FUN_0048bbf0 (0x48BBF0): mm's Player_CsAction_19.
void FUN_0048bbf0(PlayState* play, Player* self, CsCmdActorCue* cue) {
    static Color_RGBA8 sPrimColor = { 255, 255, 255, 0 }; // mm's D_8085E3A4
    static Color_RGBA8 sEnvColor = { 0, 128, 128, 0 };    // mm's D_8085E3A8
    struct_8085E368* posInfo;
    Vec3f effectPos;
    Vec3f randPos;

    FUN_00507e14(play, self, D_00691170[self->transformation]);

    if (self->rightHandType != 0xFF) {
        self->rightHandType = 0xFF;
    } else {
        posInfo = &D_00691184[self->transformation];
        randPos.x = Rand_CenteredFloat(posInfo->range.x) + posInfo->base.x;
        randPos.y = Rand_CenteredFloat(posInfo->range.y) + posInfo->base.y;
        randPos.z = Rand_CenteredFloat(posInfo->range.z) + posInfo->base.z;
        FUN_0022452c(&self->shieldMf, &randPos, &effectPos);
        EffectSsKirakira_SpawnDispersed(play, &effectPos, &gZeroVec3f, &gZeroVec3f, &sPrimColor, &sEnvColor, 600, -10);
    }
}
}
