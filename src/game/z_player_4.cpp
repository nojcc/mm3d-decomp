/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_player_actor/z_player.c: more of the player's functions, apart from z_player.cpp's
 * Player_AnimSfx_PlayVoice and Player_CsAction_9, whose calls armcc would inline here. Animations are indices and
 * times are scaled for 30 fps. MM3D's differences:
 * - FUN_001e9da8 (mm's Player_Action_88): it stores the pad the player reads (0x1E9DBC); the statue comes at 15 (mm's
 *   10); any of A, B, X and Y ends it early (0x1E9DDC), and otherwise it ends after 135 (mm's 90);
 *   FUN_001e62f0 is called where mm calls func_8085B384 (0x1E9E08).
 * - FUN_00203880: MM3D's limb callback; it calls FUN_00209614 and returns false. Written from the game's code.
 * - FUN_002082ec (mm's func_8085B170): it also clears unk_11EF2 and calls FUN_00224404 and FUN_002229bc.
 * - Player_CsAction_End: where mm calls func_801242B4, only the flag is tested, not the boots (0x20CC00).
 * - FUN_0020d75c (mm's Player_Action_CsAction): unchanged.
 * - FUN_002302b4 (mm's Player_Action_23): func_808345A8's time is 30 (mm's 20); the interrupt's result is compared with
 *   0 (0x230348); the sound list depends on the animation (0x23035C).
 * - FUN_0023121c (mm's Player_UpperAction_15): the catch also plays when no boomerang is thrown (0x231250), and
 *   using the held item sets two look flags (0x23125C).
 * - FUN_00231adc (mm's func_8083B23C): the morph frames are a parameter; when FUN_0022db94 holds, the animation is
 *   the Giant's Mask's 0x26 or row 49's, and three animations go straight to actionVar2 = 2 (0x231B20-0x231B60); -1
 *   plays nothing (0x231B70).
 * - FUN_0023a368 (mm's Player_Action_40): both animations are -1 (0x23A394, 0x23A3D0), and the count is 23 (mm's 15).
 * - FUN_0023d798 (mm's Player_Action_39): the frame test is FUN_0022dc64 (0x23D7D8); FUN_001f1664 is mm's
 *   func_808309CC.
 * - FUN_00417334 (mm's Player_Action_WaitForCutscene): unchanged; FUN_001f8e28 is the draw function that mm's
 *   func_80859CE0 sets, and mm's Player_Action_CsAction is inlined (0x41739C-0x417420).
 * - FUN_0025f1d8 (mm's Player_Action_42, throwing): the frame test of the interrupt is FUN_0022dd30 (0x25F244); the
 *   throw is at frame 2 (mm's 3; 0x25F290), and with the Giant's Mask both speeds come from D_0068D59C
 *   (0x25F2A8-0x25F2C0). */
#include "global.h"
#include "grezzo/unk_00729000.h"

extern "C" {

// mm's Player_Action_88 (the Elegy of Emptiness).
void FUN_001e9da8(Player* self, PlayState* play) {
    self->pad = CONTROLLER1(&play->state);
    self->av2.actionVar2++;

    if (self->av2.actionVar2 == 15) {
        FUN_001f0548(play, self);
    } else if (((self->av2.actionVar2 > 15) &&
                CHECK_BTN_ANY(self->pad->buttonsPressed, PAD_A | PAD_B | PAD_X | PAD_Y)) ||
               (self->av2.actionVar2 > 135)) {
        play->msgCtx.ocarinaMode = OCARINA_MODE_END;
        FUN_001e62f0(&self->actor, play, -6.0f);
    }
}

s32 FUN_00203880(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* actor) {
    FUN_00209614(play, limbIndex, mtx, actor);
    return false;
}

// mm's func_8082DC64.
void Player_CsAction_End(PlayState* play, Player* self, CsCmdActorCue* cue) {
    if (self->stateFlags1 & PLAYER_STATE1_8000000) {
        FUN_00200ab4(play, self);
        func_8082DC64(play, self);
    } else {
        FUN_001fe9bc(self, play);
        if (!FUN_0022a6b4(self, play)) {
            FUN_0022ef94(self, play);
        }
    }

    self->csAction = PLAYER_CSACTION_NONE;
    self->viewMode = PLAYER_VIEW_NONE;
}

// mm's func_8085AD5C.
static inline void func_8085AD5C(PlayState* play, Player* self, s32 csAction) {
    if ((csAction != PLAYER_CSACTION_1) && (csAction != PLAYER_CSACTION_WAIT) && (csAction != PLAYER_CSACTION_20) &&
        (csAction != PLAYER_CSACTION_END)) {
        FUN_00211734(play, self);
    }
}

// mm's Player_Action_CsAction.
void FUN_0020d75c(Player* self, PlayState* play) {
    if (self->csAction != self->prevCsAction) {
        D_0068D59C.unk_260 = self->skelAnime.unk_3C.unk_22;
        FUN_0022ad20(self);

        self->prevCsAction = self->csAction;
        func_8085AD5C(play, self, self->csAction);
        FUN_001dec28(play, self, NULL, &D_0068FE10[self->csAction]);
    }

    FUN_001dec28(play, self, NULL, &D_00690330[self->csAction]);
}

// mm's func_8082DE50.
static inline void func_8082DE50(PlayState* play, Player* self) {
    FUN_0020bea8(play, self);
    FUN_00211734(play, self);
}

// mm's func_8082DAD4.
static inline void func_8082DAD4(Player* self) {
    Player_StopHorizontalMovement(self);
    self->viewMode = PLAYER_VIEW_NONE;
}

// mm's func_8085B170.
void FUN_002082ec(PlayState* play, Player* self) {
    func_8082DE50(play, self);
    FUN_001d2ec8(play, self, (void*)FUN_001f44a4, 0);
    FUN_0022c284(play, self, 0x132);
    self->unk_11EF2 = 0;
    self->stateFlags2 |= PLAYER_STATE2_80;
    func_8082DAD4(self);
    FUN_00224404(&D_00729000);
    FUN_002229bc(play, 0);
    Player_AnimSfx_PlayVoice(self, 0x1000806);
}

// mm's func_808345A8, with 30 frames for mm's 20.
static inline void func_808345A8(Player* self) {
    if ((self->invincibilityTimer > 0) && (self->invincibilityTimer < 30)) {
        self->invincibilityTimer = 30;
    }
}

void FUN_002302b4(Player* self, PlayState* play) {
    self->stateFlags2 |= PLAYER_STATE2_20;

    func_808345A8(self);
    if (self->stateFlags1 & PLAYER_STATE1_20000000) {
        PlayerAnimation_Update(play, &self->skelAnime);
    } else {
        s32 interruptResult = Player_TryActionInterrupt(play, self, &self->skelAnime, 16.0f);

        if (interruptResult != PLAYER_INTERRUPT_NEW_ACTION) {
            if (PlayerAnimation_Update(play, &self->skelAnime) || (interruptResult > PLAYER_INTERRUPT_NEW_ACTION)) {
                FUN_002265d0(self, play);
            }
        }
    }

    if (self->skelAnime.unk_3C.animation == 0xDA) {
        FUN_002316ec(self, D_00690B5C);
    } else {
        FUN_002316ec(self, D_00690B6C);
    }
}

s32 FUN_0023121c(Player* self, PlayState* play) {
    if (FUN_00236bb0(play, self)) {
        return true;
    }

    if ((self->stateFlags3 & PLAYER_STATE3_ZORA_BOOMERANG_CAUGHT) ||
        !(self->stateFlags1 & PLAYER_STATE1_ZORA_BOOMERANG_THROWN)) {
        FUN_001f15a0(play, self, Player_UpperAction_16);
        FUN_002389a0(&self->skelAnimeUpper, play, 0x2B8);
        self->stateFlags3 &= ~PLAYER_STATE3_ZORA_BOOMERANG_CAUGHT;
        Player_PlaySfx(self, NA_SE_PL_CATCH_BOOMERANG);
        Player_AnimSfx_PlayVoice(self, 0x10007F9);
        return true;
    }

    if (D_0068D59C.useHeldItem == true) {
        self->lookFlags |= PLAYER_LOOK_20000000 | PLAYER_LOOK_1000;
    }

    return false;
}

void FUN_00231adc(Player* self, PlayState* play, f32 morphFrames) {
    s32 anim;

    FUN_001d2ec8(play, self, (void*)FUN_001dd828, 1);

    if (FUN_0022db94(self)) {
        if (self->currentMask == PLAYER_MASK_GIANT) {
            anim = 0x26;
        } else if ((self->skelAnime.unk_3C.animation == 0x2A7) || (self->skelAnime.unk_3C.animation == 0x2AA) ||
                   (self->skelAnime.unk_3C.animation == 0x2AD)) {
            self->av2.actionVar2 = 2;
            return;
        } else {
            anim = D_0068E024[49][self->modelAnimType];
        }
    } else {
        anim = D_0068E024[PLAYER_ANIMGROUP_wait2waitR][self->modelAnimType];
    }

    if (anim != -1) {
        FUN_00226e64(play, self, anim, morphFrames);
        self->av2.actionVar2 = 1;
    }
}

void FUN_0023a368(Player* self, PlayState* play) {
    if (PlayerAnimation_Update(play, &self->skelAnime)) {
        FUN_00231990(play, self, -1);
        self->av2.actionVar2 = 23;
    } else if (self->av2.actionVar2 != 0) {
        self->av2.actionVar2--;
        if (self->av2.actionVar2 == 0) {
            FUN_0022c1cc(self, -1, play);
            self->stateFlags1 &= ~PLAYER_STATE1_CARRYING_ACTOR;
            Player_AnimSfx_PlayVoice(self, 0x10007FE);
        }
    }
}

void FUN_0023d798(Player* self, PlayState* play) {
    if (PlayerAnimation_Update(play, &self->skelAnime)) {
        FUN_002265d0(self, play);
    } else if (FUN_0022dc64(&self->skelAnime, 6.0f, 1.0f)) {
        Actor* heldActor = self->heldActor;

        heldActor->world.rot.y = self->actor.shape.rot.y;
        heldActor->speed = 10.0f;
        heldActor->velocity.y = 20.0f;
        FUN_001f1664(play, self);
        Player_PlaySfx(self, NA_SE_PL_THROW);
        Player_AnimSfx_PlayVoice(self, 0x10007F9);
    }
}

#ifdef NON_MATCHING
// mm's Player_Action_90. 6 words off: the registers of the mask's 0 and the boots' 1.
void FUN_001ddfb0(Player* self, PlayState* play) {
    self->stateFlags2 |= PLAYER_STATE2_40;

    PlayerAnimation_Update(play, &self->skelAnime);
    self->unk_12AE4 = 1.0f - (self->skelAnime.unk_3C.curFrame / self->skelAnime.unk_3C.endFrame);

    if (!(self->stateFlags1 & PLAYER_STATE1_100)) {
        self->prevMask = self->currentMask;

        gCommonData.save.unk_0000 = self->currentMask = PLAYER_MASK_NONE;

        self->currentBoots = 1;
        self->prevBoots = 1;
        func_80123140(play, self);
        FUN_001e62f0(&self->actor, play, -6.0f);
        self->unk_12AE4 = 0.0f;
        self->unk_12AA1 = 29;
    }
}
#endif

#ifdef NON_MATCHING
// mm's func_808411D4. 8 words off: the registers of the two differences (0x1EAB60).
s32 FUN_001eab48(PlayState* play, Player* self, f32* arg2, s32 arg3) {
    s32 sp2C = sqrtf(SQ(self->unk_3A0.x - self->actor.world.pos.x) + SQ(self->unk_3A0.z - self->actor.world.pos.z));
    s16 var_v1 = Math_Vec3f_Yaw(&self->actor.world.pos, &self->unk_3A0);
    if (sp2C < arg3) {
        *arg2 = 0.0f;
        var_v1 = self->actor.shape.rot.y;
    }
    if (FUN_001efa70(play, self, NULL, *arg2, var_v1, 2)) {
        return 0;
    }
    return sp2C;
}
#endif

#ifdef NON_MATCHING
// mm's PlayerAnimation_Change: here the skeleton's virtual change.
// 5 words off: the order of the animation's arguments (0x227AD0) and the register of the 0 in
// unk_89 (0x227AF4).
void FUN_00227a68(Player* self, PlayState* play) {
    self->stateFlags2 |= (PLAYER_STATE2_20 | PLAYER_STATE2_40);

    if (self->skelAnime.unk_3C.animation != 218) {
        self->unk_11ECD = 60;
    }

    if (PlayerAnimation_Update(play, &self->skelAnime)) {
        if (self->skelAnime.unk_3C.animation == 218) {
            FUN_002265d0(self, play);
        } else {
            PlayerAnimation_Change(play, &self->skelAnime, 218, PLAYER_ANIM_ADJUSTED_SPEED, 0.0f,
                                   FUN_00224424(&self->skelAnime, 218), ANIMMODE_ONCE, -3.0f);
            SkelAnime_SetUnk89(&self->skelAnime, 0);
            self->yaw = self->actor.shape.rot.y;
            self->unk_11ECD = 10;
        }
    }

    func_808345A8(self);
}
#endif

// mm's func_80859CE0.
static inline void func_80859CE0(PlayState* play, Player* self, s32 arg2) {
    self->actor.draw = FUN_001f8e28;
}

// mm's Player_Action_WaitForCutscene.
void FUN_00417334(Player* self, PlayState* play) {
    if ((DECR(self->av2.csDelayTimer) == 0) && Player_StartCsAction(play, self)) {
        func_80859CE0(play, self, 0);
        FUN_001d2ec8(play, self, (void*)FUN_0020d75c, 0);
        FUN_0020d75c(self, play);
    }
}

// mm's func_808313A8.
static inline s32 func_808313A8(PlayState* play, Player* self, Actor* heldActor) {
    if (heldActor == NULL) {
        func_8082DE50(play, self);
        FUN_002265d0(self, play);
        return true;
    }
    return false;
}

// mm's func_808409A8.
static inline void func_808409A8(PlayState* play, Player* self, f32 speed, f32 yVelocity) {
    Actor* heldActor = self->heldActor;

    if (!func_808313A8(play, self, heldActor)) {
        heldActor->world.rot.y = self->actor.shape.rot.y;
        heldActor->speed = speed;
        heldActor->velocity.y = yVelocity;
        FUN_001f1664(play, self);
        Player_PlaySfx(self, NA_SE_PL_THROW);
        Player_AnimSfx_PlayVoice(self, NA_SE_VO_LI_SWORD_N);
    }
}

// mm's Player_Action_42 (throwing).
void FUN_0025f1d8(Player* self, PlayState* play) {
    f32 speedTarget;
    s16 yawTarget;

    Player_DecelerateToZero(self);

    if (PlayerAnimation_Update(play, &self->skelAnime) ||
        ((FUN_0022dd30(&self->skelAnime, 8.0f) >= 0.0f) &&
         Player_GetMovementSpeedAndYaw(self, &speedTarget, &yawTarget, SPEED_MODE_CURVED, play))) {
        FUN_002265d0(self, play);
    } else if (FUN_0022dc64(&self->skelAnime, 2.0f, 1.0f)) {
        f32 speed = 8.0f;
        f32 yVelocity = 12.0f;

        if (self->currentMask == PLAYER_MASK_GIANT) {
            speed = D_0068D59C.unk_180;
            yVelocity = D_0068D59C.unk_184;
        }

        func_808409A8(play, self, self->speedXZ + speed, yVelocity);
    }
}
}
