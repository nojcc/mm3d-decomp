/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Rail_Skb/z_en_rail_skb.c. `this` is `self` in C++ as in zeldaret/oot3d.
 * func_80B72100 reads the choice with Message_GetChoiceIndex (0x400B78). func_80B712FC and func_80B71488 are static:
 * MM3D inlines them into func_80B7123C, whose color filter is MM3D's own (intensity 160 for 21 frames, where mm has 255
 * for 8). The shadow fades in by 13 a frame up to 242, mm's 20 up to 235. func_80B71A08 is static: MM3D inlines it.
 * func_80B71354 is static: MM3D inlines it into func_80B70FF8, and it is MM3D's own: it plays no
 * NA_SE_EN_STALKID_ATTACK, changes to animation 15 when actionFunc is FUN_004a3690 (an action function mm does not
 * have) and to ENRAILSKB_ANIM_2 otherwise, and clears unk_1000. func_80B70FF8 waits for unk_3F2 to pass 8 where mm
 * waits for it to reach 6 (20 fps to 30 fps). func_80B716A8 (NON_MATCHING) begins with the half of mm's func_80B72880
 * that drops the skeleton's truce without the Captain's Hat (calling FUN_0045d368, mm's func_80B70FA0), and inlines the
 * static func_80B71D8C, func_80B7285C and func_80B72830, and FUN_004bb81c (mm's func_80B717C8). FUN_00430c48 (mm's
 * EnRailSkb_Destroy) also frees the skeleton (0x430C60). func_80B717E0 inlines func_80B71F3C, func_80B72100 and
 * FUN_004e3b8c (mm's func_80B71650). MM3D's: unk_3FA counts down (0x400AF8; mm clears it), and is set to 2 every third
 * frame (0x400B3C to 0x400B5C; mm's 1 every second frame); an event is queued for the notebook before both textboxes
 * close (0x400D44, 0x400DD4). */
#include "game/actors/En_Rail_Skb/z_en_rail_skb.h"

extern "C" {

void func_80B723F8(EnRailSkb* self) {
    self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE);
    self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
    self->actor.flags |= ACTOR_FLAG_FREEZE_EXCEPTION;
    self->actor.hintId = TATL_HINT_ID_NONE;
    self->actor.textId = 0;
}

static void func_80B712FC(EnRailSkb* self) {
    self->unk_3F2 = 0;
    self->actionFunc = func_80B71314;
}

static void func_80B71488(EnRailSkb* self) {
    self->unk_402 |= 0x40;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    if (self->unk_2E0 != 0) {
        self->unk_2E4 = self->unk_2E0 - 1;
    } else {
        self->unk_2E4 = self->unk_2E8 - 1;
    }
    self->actionFunc = func_80B714D8;
}

void func_80B7123C(EnRailSkb* self, PlayState* play) {
    if (self->drawDmgEffTimer == 0) {
        self->drawDmgEffTimer = 0;
        self->drawDmgEffScale = 0.0f;
        self->drawDmgEffAlpha = 0.0f;
        if (self->actor.colChkInfo.health != 0) {
            Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
            Actor_ChangeAnimationByInfo(&self->skelAnime, &sEnRailSkbAnimationInfo, ENRAILSKB_ANIM_3);
            Actor_PlaySfx(&self->actor, NA_SE_EN_STALKID_DAMAGE);
            self->unk_402 |= 1;
            func_80B712FC(self);
        } else {
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 40, NA_SE_EN_STALKID_DEAD);
            func_80B71488(self);
        }
    }
}

static void func_80B71A08(EnRailSkb* self) {
    Actor_PlaySfx(&self->actor, NA_SE_EN_STALKID_ATTACK);
    Actor_ChangeAnimationByInfo(&self->skelAnime, &sEnRailSkbAnimationInfo, ENRAILSKB_ANIM_2);
    self->actionFunc = func_80B71A58;
}

void func_80B71954(EnRailSkb* self, PlayState* play) {
    s16 sp36 = Math_Vec3f_Yaw(&self->actor.world.pos, &self->unk_22C->actor.world.pos);
    f32 sp30 = Math_Vec3f_DistXZ(&self->actor.world.pos, &self->unk_22C->actor.world.pos);

    Math_SmoothStepToS(&self->actor.shape.rot.y, sp36, 1, 0x71C, 0xB6);
    self->actor.world.rot = self->actor.shape.rot;
    if (sp30 < 80.0f) {
        func_80B71A08(self);
    }
    Actor_MoveWithGravity(&self->actor);
}

void func_80B715AC(EnRailSkb* self, PlayState* play) {
    if (Math_SmoothStepToF(&self->actor.shape.yOffset, 0.0f, 0.5f, 500.0f, 10.0f) == 0.0f) {
        FUN_0045d368(self);
    } else {
        func_80B72430(self, play, 1);
    }

    if (self->actor.shape.shadowAlpha != 255) {
        if (self->actor.shape.shadowAlpha >= 242) {
            self->actor.shape.shadowAlpha = 255;
        } else {
            self->actor.shape.shadowAlpha += 13;
        }
    }
}

void func_80B71EA8(EnRailSkb* self, PlayState* play) {
    if (Math_SmoothStepToF(&self->actor.shape.yOffset, 0.0f, 0.5f, 500.0f, 10.0f) != 0.0f) {
        func_80B72430(self, play, 1);
    }

    if (self->actor.shape.shadowAlpha != 255) {
        if (self->actor.shape.shadowAlpha >= 242) {
            self->actor.shape.shadowAlpha = 255;
        } else {
            self->actor.shape.shadowAlpha += 13;
        }
    }
}

static void func_80B70FA0(EnRailSkb* self) {
    self->unk_3F2 = 0;
    if (self->actionFunc != func_80B716A8) {
        Actor_ChangeAnimationByInfo(&self->skelAnime, &sEnRailSkbAnimationInfo, ENRAILSKB_ANIM_0);
    }
    self->actionFunc = func_80B70FF8;
}

void func_80B710E4(EnRailSkb* self, PlayState* play) {
    if (self->actor.colorFilterTimer == 0) {
        func_80B70FA0(self);
    }
}

static void func_80B7151C(EnRailSkb* self) {
    self->actor.shape.yOffset = -5000.0f;
    self->actor.colChkInfo.health = 2;
    self->unk_402 = 0;
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    Actor_PlaySfx(&self->actor, NA_SE_EN_STALKID_APPEAR);
    self->actor.draw = EnRailSkb_Draw;
    self->actor.shape.shadowAlpha = 0;
    self->actor.shape.rot.y = self->actor.world.rot.y;
    Actor_ChangeAnimationByInfo(&self->skelAnime, &sEnRailSkbAnimationInfo, ENRAILSKB_ANIM_1);
    self->actionFunc = func_80B715AC;
}

void func_80B714D8(EnRailSkb* self, PlayState* play) {
    if (self->actor.draw != NULL) {
        self->actor.draw = NULL;
    }

    if (self->unk_2E0 == self->unk_2E4) {
        func_80B7151C(self);
    }
}

void func_80B71DF0(EnRailSkb* self) {
    if (self->actionFunc == func_80B714D8) {
        self->actor.shape.yOffset = -5000.0f;
        self->actor.colChkInfo.health = 2;
        self->unk_402 = 0;
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        self->actor.draw = EnRailSkb_Draw;
        self->actor.shape.shadowAlpha = 0;
        self->actor.shape.rot.y = self->actor.world.rot.y;
    } else if ((self->actionFunc == func_80B7114C) && (self->drawDmgEffTimer > 1)) {
        self->drawDmgEffTimer = 0;
    }

    Actor_ChangeAnimationByInfo(&self->skelAnime, &sEnRailSkbAnimationInfo, ENRAILSKB_ANIM_11);
    self->actionFunc = func_80B71EA8;
}

// mm's func_80B71650: it clears unk_3FE and sets func_80B716A8, where func_80B70FA0 clears unk_3F2 and sets
// func_80B70FF8; the two share their shape.
void FUN_004e3b8c(EnRailSkb* self) {
    self->unk_3FE = 0;
    if (self->actionFunc != func_80B70FF8) {
        Actor_ChangeAnimationByInfo(&self->skelAnime, &sEnRailSkbAnimationInfo, ENRAILSKB_ANIM_0);
    }
    self->actionFunc = func_80B716A8;
}

static void func_80B71354(EnRailSkb* self) {
    if (self->actionFunc != FUN_004a3690) {
        Actor_ChangeAnimationByInfo(&self->skelAnime, &sEnRailSkbAnimationInfo, ENRAILSKB_ANIM_2);
    } else {
        Actor_ChangeAnimationByInfo(&self->skelAnime, &sEnRailSkbAnimationInfo, 15);
    }
    self->unk_1000 = 0;
    self->actionFunc = func_80B713A4;
}

void func_80B70FF8(EnRailSkb* self, PlayState* play) {
    s16 temp_v0 = self->actor.yawTowardsPlayer - self->actor.shape.rot.y;

    if (self->actor.xzDistToPlayer < 65.0f) {
        if ((ABS_ALT(temp_v0) < 0x2AAA) && (self->unk_3F2 > 8)) {
            func_80B71354(self);
        }
    }

    if (self->unk_3F2 <= 8) {
        self->unk_3F2++;
    }

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.world.rot.y, 1, 0x71C, 0xB6);
}

void FUN_004bb81c(EnRailSkb* self) {
    self->unk_3F2 = 0;
    self->actionFunc = func_80B717E0;
}

static void func_80B71D8C(EnRailSkb* self, PlayState* play, EnRailSkbUnkFunc unkFunc) {
    Actor* actor = play->actorCtx.actorLists[ACTORCAT_ENEMY].head;

    while (actor != NULL) {
        if (actor->id == ACTOR_EN_RAIL_SKB) {
            unkFunc((EnRailSkb*)actor);
        }
        actor = actor->next;
    }
}

static void func_80B71F3C(EnRailSkb* self, PlayState* play) {
    if (((self->unk_400 == 0x13ED) || (self->unk_400 == 0x13F5)) && (self->unk_3F2 != 1)) {
        func_80B71D8C(self, play, func_80B71DF0);
        FUN_004bb81c(self);
        self->unk_3F2 = 1;
    }

    if (Message_ShouldAdvance(play)) {
        switch (self->unk_400) {
            case 0x13EC:
                Message_StartTextbox(play, 0x13ED, &self->actor);
                self->unk_400 = 0x13ED;
                break;

            case 0x13ED:
                Message_StartTextbox(play, 0x13EE, &self->actor);
                self->unk_400 = 0x13EE;
                break;

            case 0x13EE:
                Message_StartTextbox(play, 0x13EF, &self->actor);
                self->unk_400 = 0x13EF;
                break;

            case 0x13EF:
            case 0x13F5:
                Message_StartTextbox(play, 0x13F0, &self->actor);
                self->unk_400 = 0x13F0;
                break;

            case 0x13F1:
                Message_StartTextbox(play, 0x13F2, &self->actor);
                self->unk_400 = 0x13F2;
                break;

            case 0x13F2:
                if (self->unk_3FC == 1) {
                    Message_StartTextbox(play, 0x13F4, &self->actor);
                    self->unk_400 = 0x13F4;
                } else {
                    Message_BombersNotebookQueueEvent(play, 28, -1);
                    Message_CloseTextbox(play);
                    func_80B71D8C(self, play, FUN_004e3b8c);
                }
                break;

            case 0x13F3:
                Message_StartTextbox(play, 0x13F2, &self->actor);
                self->unk_400 = 0x13F2;
                self->unk_3FC = 1;
                break;

            case 0x13F4:
                Message_BombersNotebookQueueEvent(play, 28, -1);
                Message_CloseTextbox(play);
                func_80B71D8C(self, play, FUN_004e3a30);
                break;

            default:
                break;
        }
    }
}

static void func_80B72100(EnRailSkb* self, PlayState* play) {
    if (Message_ShouldAdvance(play)) {
        if (Message_GetChoiceIndex() == 0) {
            Audio_PlaySfx_MessageDecide();
            Message_StartTextbox(play, 0x13F1, &self->actor);
            self->unk_400 = 0x13F1;
        } else {
            Audio_PlaySfx_MessageDecide();
            Message_StartTextbox(play, 0x13F3, &self->actor);
            self->unk_400 = 0x13F3;
        }
    }
}

void func_80B717E0(EnRailSkb* self, PlayState* play) {
    if (self->unk_3FA != 0) {
        self->unk_3FA--;
    }

    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_NONE:
        case TEXT_STATE_NEXT:
        case TEXT_STATE_CLOSING:
            break;

        case TEXT_STATE_FADING:
            if ((play->gameplayFrames % 3) == 0) {
                self->unk_3FA = 2;
            }
            break;

        case TEXT_STATE_CHOICE:
            func_80B72100(self, play);
            break;

        case TEXT_STATE_EVENT:
            func_80B71F3C(self, play);
            break;

        case TEXT_STATE_DONE:
            if (Message_ShouldAdvance(play)) {
                FUN_004e3b8c(self);
            }
            break;

        default:
            break;
    }
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 1, 0x71C, 0xB6);
}

#ifdef NON_MATCHING
// 35 words off, registers only: armcc keeps 1 in a register for unk_3FE and func_80B72830's store (and builds
// ACTOR_EN_RAIL_SKB from it, 1 + 0x1A0); the game materialises 1 at each and loads 0x1A1 from the pool.
static void func_80B72830(EnRailSkb* self, s16 arg1) {
    if (self->actor.parent == NULL) {
        self->unk_3F8 = arg1;
    } else {
        ((EnRailSkb*)self->actor.parent)->unk_3F8 = arg1;
    }
}

static s32 func_80B7285C(EnRailSkb* self) {
    if (self->actor.parent == NULL) {
        return self->unk_3F8;
    }
    return ((EnRailSkb*)self->actor.parent)->unk_3F8;
}

void func_80B716A8(EnRailSkb* self, PlayState* play) {
    if (Player_GetMask(play) != PLAYER_MASK_CAPTAIN) {
        self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
        self->actor.flags &= ~ACTOR_FLAG_FREEZE_EXCEPTION;
        self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE);
        self->actor.hintId = TATL_HINT_ID_STALCHILD;
        self->actor.textId = 0;
        FUN_0045d368(self);
        return;
    }

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->unk_3FE = 1;
        func_80B71D8C(self, play, func_80B723F8);
        if (!func_80B7285C(self)) {
            Message_StartTextbox(play, 0x13EC, &self->actor);
            self->unk_400 = 0x13EC;
            func_80B72830(self, 1);
        } else {
            Message_StartTextbox(play, 0x13F5, &self->actor);
            self->unk_400 = 0x13F5;
        }
        Actor_ChangeAnimationByInfo(&self->skelAnime, &sEnRailSkbAnimationInfo, ENRAILSKB_ANIM_12);
        FUN_004bb81c(self);
    } else if ((self->actor.xzDistToPlayer < 100.0f) && !(self->collider.base.acFlags & AC_HIT)) {
        Actor_OfferTalk(&self->actor, play, 100.0f);
    }
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.world.rot.y, 1, 0x71C, 0xB6);
}
#endif

void FUN_00430c48(Actor* thisx, PlayState* play) {
    EnRailSkb* self = (EnRailSkb*)thisx;

    Collider_DestroyJntSph(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
