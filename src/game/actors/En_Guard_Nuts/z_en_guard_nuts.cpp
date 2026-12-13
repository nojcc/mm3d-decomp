/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Guard_Nuts/z_en_guard_nuts.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits: SkelAnime_Update
 * is FUN_004cfab0; mm's file-level D_80ABBE20 is PlayState's unk_CDCC; in the D_80ABBE20 == 1 branch the walk
 * animation is changed only when animIndex is neither WALK nor WALK_2 (mm's: not WALK); and func_80ABB540 (static:
 * MM3D inlines it) changes to GUARD_NUTS_ANIM_WALK_2 (mm's GUARD_NUTS_ANIM_WALK) and sets timer 24 (mm's 16, scaled
 * for 30 fps). EnGuardNuts_Update tests eyeState > 2 (mm >= 3) and checks the walk frames with FUN_004cfac0
 * (mm's Animation_OnFrame). func_80ABB590 is the talk action: WALK above text index 7 and WALK_2 below,
 * timer 24 on advance and 3 on the head bob (mm's 16 and 2). */
#include "game/actors/En_Guard_Nuts/z_en_guard_nuts.h"

extern "C" {

// The text ids and the response table are adjacent. func_80ABB590's text-id load is the response table minus 20.
u16 sEnGuardNutsTextIds[] = { 0x0824, 0x0825, 0x0826, 0x082D, 0x0827, 0x0828, 0x0829, 0x082A, 0x082B, 0x082C };
s16 D_80ABBE38[] = { 0, 0, 2, 1, 0, 0, 2, 0, 0, 2 };

static void func_80ABB540(EnGuardNuts* self) {
    EnGuardNuts_ChangeAnim(self, GUARD_NUTS_ANIM_WALK_2);
    self->targetHeadPos.x = self->targetHeadPos.y = 0;
    self->timer = 24;
    self->state = GUARD_NUTS_TALKING_STATE;
    self->actionFunc = func_80ABB590;
}

void EnGuardNuts_Wait(EnGuardNuts* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 phi_a1;
    s16 yawDiff;

    FUN_004cfab0(&self->skelAnime);
    yawDiff = ABS_ALT(BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.home.rot.y));
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        func_80ABB540(self);
        return;
    }
    if (yawDiff > 0x6000) {
        play->unk_CDCC = 2;
    }
    if (player->transformation == PLAYER_FORM_DEKU) {
        self->guardTextIndex = 0;
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_17_04) && (!self->hasCompletedConversation)) {
            self->guardTextIndex = 7;
        } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_12_40)) {
            self->guardTextIndex = 4;
        }
    } else {
        self->guardTextIndex = 3;
    }
    self->actor.textId = sEnGuardNutsTextIds[self->guardTextIndex];
    phi_a1 = self->actor.world.rot.y;
    if (play->unk_CDCC == 2) {
        EnGuardNuts_Burrow(self, play);
        return;
    }
    if (play->unk_CDCC == 1) {
        if ((self->animIndex != GUARD_NUTS_ANIM_WALK) && (self->animIndex != GUARD_NUTS_ANIM_WALK_2)) {
            EnGuardNuts_ChangeAnim(self, GUARD_NUTS_ANIM_WALK);
        }
        phi_a1 = (self->actor.home.rot.y + 0x8000);
    }
    if (fabsf((f32)(self->actor.shape.rot.y - phi_a1)) < 100.0f) {
        self->actor.shape.rot.y = phi_a1;
        if ((play->unk_CDCC == 1) && (self->animIndex != GUARD_NUTS_ANIM_WALK_2)) {
            EnGuardNuts_ChangeAnim(self, GUARD_NUTS_ANIM_WALK_2);
        }
    } else {
        Math_SmoothStepToS(&self->actor.shape.rot.y, phi_a1, 1, 0xBB8, 0);
    }
    if (self->targetHeadPos.x == 0) {
        if (fabsf((f32)self->actor.world.rot.y - (f32)self->actor.yawTowardsPlayer) < 10000.0f) {
            self->targetHeadPos.y = self->actor.world.rot.y - self->actor.yawTowardsPlayer;
            self->targetHeadPos.y = -self->targetHeadPos.y;
        }
    }
    Actor_OfferTalk(&self->actor, play, 70.0f);
}

#ifdef NON_MATCHING
// 1 word off: the second Message_GetState compare is bls, the game's is ble. An s8 cast makes it ble and
// replaces the nop with sxtb. MM3D walks with WALK when guardTextIndex >= 7 and WALK_2 otherwise, sets the
// advance timer to 24 and the head bob to 3, and continues while the text state is past CLOSING.
void func_80ABB590(EnGuardNuts* self, PlayState* play) {
    s16 yaw = self->actor.yawTowardsPlayer;

    if (play->unk_CDCC == 1) {
        yaw = (self->actor.home.rot.y + 0x8000);
    }
    if (fabsf((self->actor.shape.rot.y - yaw)) < 100.0f) {
        self->actor.shape.rot.y = yaw;
        if (self->guardTextIndex >= 7) {
            if (self->animIndex != GUARD_NUTS_ANIM_WALK) {
                EnGuardNuts_ChangeAnim(self, GUARD_NUTS_ANIM_WALK);
            }
        } else if (self->animIndex != GUARD_NUTS_ANIM_WALK_2) {
            EnGuardNuts_ChangeAnim(self, GUARD_NUTS_ANIM_WALK_2);
        }
        FUN_004cfab0(&self->skelAnime);
    } else {
        if (self->animIndex != GUARD_NUTS_ANIM_WALK) {
            EnGuardNuts_ChangeAnim(self, GUARD_NUTS_ANIM_WALK);
        }
        FUN_004cfab0(&self->skelAnime);
        Math_SmoothStepToS(&self->actor.shape.rot.y, yaw, 1, 0xBB8, 0);
    }
    if (Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) {
        self->targetHeadPos.y = 0;
        self->targetHeadPos.x = 0;
        if ((self->guardTextIndex == 3) && (self->animIndex == GUARD_NUTS_ANIM_WAIT_HEAD_TILT)) {
            EnGuardNuts_ChangeAnim(self, GUARD_NUTS_ANIM_WAIT_HEAD_TILT);
        }
        if (Message_ShouldAdvance(play)) {
            if (D_80ABBE38[self->guardTextIndex] != 1) {
                if (D_80ABBE38[self->guardTextIndex] == 2) {
                    Message_CloseTextbox(play);
                    play->unk_CDCC = 2;
                    SET_WEEKEVENTREG(WEEKEVENTREG_12_40);
                    EnGuardNuts_Burrow(self, play);
                } else {
                    self->guardTextIndex++;
                    Message_StartTextbox(play, sEnGuardNutsTextIds[self->guardTextIndex], &self->actor);
                    if (D_80ABBE38[self->guardTextIndex] == 2) {
                        play->unk_CDCC = 1;
                    }
                    self->timer = 24;
                }
            } else if (self->guardTextIndex != 3) {
                self->targetHeadPos.x = 0;
                self->targetHeadPos.y = self->targetHeadPos.x;
                Message_CloseTextbox(play);
                self->state = GUARD_NUTS_UNK_STATE;
                self->actionFunc = EnGuardNuts_Unburrow;
            } else {
                Message_CloseTextbox(play);
                EnGuardNuts_SetupWait(self);
            }
        }
    } else if ((Message_GetState(&play->msgCtx) > TEXT_STATE_CLOSING) && (play->unk_CDCC == 0)) {
        if ((self->guardTextIndex == 0) || (self->guardTextIndex == 3) || (self->guardTextIndex >= 7)) {
            if (self->timer == 0) {
                self->timer = 3;
                self->targetHeadPos.y ^= 0x2000;
            }
        } else if (self->timer == 0) {
            self->timer = 3;
            self->targetHeadPos.x ^= 0x2000;
        }
    }
}

// 2 words off: in the tail call to FUN_002130a4 the game sets r0 (play) before r1 (&play->colChkCtx); armcc sets r1
// first. The actor calls take thisx (10 more off with &self->actor: play and the zero swap r6 and r7).
void EnGuardNuts_Update(Actor* thisx, PlayState* play) {
    EnGuardNuts* self = (EnGuardNuts*)thisx;
    s32 pad;

    if (self->blinkTimer == 0) {
        self->eyeState++;
        if (self->eyeState > 2) {
            self->eyeState = 0;
            self->blinkTimer = TRUNCF_BINANG(Rand_ZeroFloat(60.0f)) + 20;
        }
    }
    if ((self->animIndex == GUARD_NUTS_ANIM_WALK) &&
        (FUN_004cfac0(&self->skelAnime, 1.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 5.0f, 2.0f / 3))) {
        Actor_PlaySfx(thisx, NA_SE_EN_NUTS_WALK);
    }

    self->actionFunc(self, play);
    Actor_SetFocus(thisx, 40.0f);
    Math_SmoothStepToS(&self->headRot.x, self->targetHeadPos.x, 1, 0xBB8, 0);
    Math_SmoothStepToS(&self->headRot.y, self->targetHeadPos.y, 1, 0xBB8, 0);

    if (self->blinkTimer != 0) {
        self->blinkTimer--;
    }
    if (self->timer != 0) {
        self->timer--;
    }

    Actor_MoveWithGravity(thisx);
    Actor_UpdateBgCheckInfo(play, thisx, 20.0f, 20.0f, 60.0f,
                            UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_8 |
                                UPDBGCHECKINFO_FLAG_10);
    if ((self->state != GUARD_NUTS_BURROWED_STATE) && (self->state != GUARD_NUTS_UNK_STATE)) {
        Collider_UpdateCylinder(thisx, &self->collider);
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    }
}
#endif
}
