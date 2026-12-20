/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rz/z_en_rz.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: EnRz_Update's
 * blink uses MM3D's frame-scaled Rand_S16Offset (FUN_001f7488, same arguments) and tests `eyeIndex >= 3` (cmp #3,
 * where mm's `> 2` gives cmp #2); CollisionCheck_SetOC is FUN_002130a4. EnRz_ChangeAnimLoop is static: MM3D inlines it
 * into func_80BFBE70, which calls EnRz_ChangeAnim out of line with MM3D's animation indices. The skeleton update
 * is SkelAnime_Update below the player animations and slot 8 of the skeleton from EN_RZ_ANIM_LINK_NORMAL_WAIT_FREE
 * on. func_80BFC214 is in z_en_rz_2.cpp; func_80BFC36C queues MM3D's bombers' notebook event 0x4F when the heart piece
 * was had; the Rosa sisters' music is FUN_0018d7e8 from world.pos, where mm copies projectedPos; the
 * received-heart-piece event is MM3D's 49. */
#include "game/actors/En_Rz/z_en_rz.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words off: this + 0x800 for shadowPos.y is formed in r1 where the game has r0, as in EnYb_ActorShadowFunc.
// MM3D compares the floor's height above the old position.
void EnRz_ActorShadowFunc(Actor* thisx, Lights* mapper, PlayState* play) {
    Vec3f oldPos;
    EnRz* self = (EnRz*)thisx;

    if (self->animIndex == EN_RZ_ANIM_LINK_DANCE) {
        f32 tempScale = (((27.0f - self->shadowPos.y) + self->actor.world.pos.y) * ((1 / 2.25f) * 0.001f)) + 0.01f;
        self->actor.scale.x = tempScale;
    }
    Math_Vec3f_Copy(&oldPos, &self->actor.world.pos);
    Math_Vec3f_Copy(&self->actor.world.pos, &self->shadowPos);
    func_800B4AEC(play, &self->actor, 50.0f);

    if (self->actor.floorHeight > oldPos.y) {
        self->actor.world.pos.y = self->actor.floorHeight;
    } else {
        self->actor.world.pos.y = oldPos.y;
    }

    ActorShadow_DrawCircle(&self->actor, mapper, play);
    Math_Vec3f_Copy(&self->actor.world.pos, &oldPos);
    self->actor.scale.x = 0.01f;
}
#endif

void EnRz_Update(Actor* thisx, PlayState* play) {
    EnRz* self = (EnRz*)thisx;

    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 40.0f, 25.0f, 40.0f, UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4);

    self->actionFunc(self, play);

    if (DECR(self->blinkTimer) == 0) {
        self->blinkTimer = FUN_001f7488(60, 60);
    }

    self->eyeIndex = self->blinkTimer;
    if (self->eyeIndex >= 3) {
        self->eyeIndex = 0;
    }
}

static void EnRz_ChangeAnimLoop(PlayState* play, EnRz* self, s16 animIndex) {
    EnRz_ChangeAnim(play, self, animIndex, ANIMMODE_LOOP, 0.0f);
}

s32 func_80BFBE70(EnRz* self, PlayState* play) {
    u16 cueId;

    if ((EN_RZ_GET_SISTER(&self->actor) == EN_RZ_JUDO) && (self->animIndex == EN_RZ_ANIM_APPLAUDING)) {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EV_CLAPPING_2P);
    }

    if (Cutscene_IsCueInChannel(play, self->cueType)) {
        Cutscene_ActorTranslateAndYaw(&self->actor, play, Cutscene_GetCueChannel(play, self->cueType));
        cueId = play->csCtx.actorCues[Cutscene_GetCueChannel(play, self->cueType)]->id;
        if (self->cueId != cueId) {
            self->cueId = cueId;
            switch (self->cueId) {
                case 1:
                    EnRz_ChangeAnimLoop(play, self, EN_RZ_ANIM_STANDING);
                    break;

                case 2:
                    EnRz_ChangeAnimLoop(play, self, EN_RZ_ANIM_ON_KNEES);
                    break;

                case 3:
                    EnRz_ChangeAnimLoop(play, self, EN_RZ_ANIM_APPLAUDING);
                    break;

                case 4:
                    EnRz_ChangeAnimLoop(play, self, EN_RZ_ANIM_LINK_DANCE);
                    break;

                default:
                    break;
            }
        }
        return true;
    }

    return false;
}

static s32 PlayerAnimation_Update(PlayState* play, SkelAnime* skelAnime) {
    return skelAnime->vfunc_20(play);
}

static s32 EnRz_UpdateSkelAnime(EnRz* self, PlayState* play) {
    if (self->animIndex < EN_RZ_ANIM_LINK_NORMAL_WAIT_FREE) {
        return SkelAnime_Update(&self->skelAnime);
    } else {
        return PlayerAnimation_Update(play, &self->skelAnime);
    }
}

static void EnRz_ChangeAnimLoopMorph(PlayState* play, EnRz* self, s16 animIndex) {
    EnRz_ChangeAnim(play, self, animIndex, ANIMMODE_LOOP, -5.0f);
}

static void func_80BFBDFC(PlayState* play) {
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_ROSA_SISTERS_HEART_PIECE)) {
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_RECEIVED_ROSA_SISTERS_HP, -1);
    }
    Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_ROSA_SISTERS, -1);
}

static s32 func_80BFBFAC(EnRz* self, PlayState* play) {
    if (self->actor.csId == CS_ID_NONE) {
        Message_StartTextbox(play, 0x2925, &self->actor);
        self->actionFunc = func_80BFC078;
    } else if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
        CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        CutsceneManager_Queue(self->actor.csId, 1);
        return false;
    } else if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_Start(self->actor.csId, &self->actor);
        return true;
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
    return false;
}

#ifdef NON_MATCHING
// 2 words off: the address of func_80BFC3F8 is stored through r1 where the game has r0.
void func_80BFC078(EnRz* self, PlayState* play) {
    EnRz_UpdateSkelAnime(self, play);

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (Message_GetCurrentTextId()) {
            case 0x2927:
            case 0x2928:
                Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                SET_WEEKEVENTREG(WEEKEVENTREG_77_04);
                break;

            default:
                Message_CloseTextbox(play);
                self->actionFunc = func_80BFC3F8;
                if (self->animIndex != EN_RZ_ANIM_LINK_DANCE) {
                    EnRz_ChangeAnimLoopMorph(play, self, EN_RZ_ANIM_DANCE);
                    if (self->sister != NULL) {
                        EnRz_ChangeAnimLoopMorph(play, self->sister, EN_RZ_ANIM_DANCE);
                    }
                }
                break;
        }
    }

    if (EN_RZ_GET_SISTER(&self->actor) == EN_RZ_JUDO) {
        FUN_0018d7e8(SEQ_PLAYER_BGM_SUB, &self->actor.world.pos, NA_BGM_ROSA_SISTERS, 900.0f);
    }
}
#endif

void func_80BFC36C(EnRz* self, PlayState* play) {
    EnRz_UpdateSkelAnime(self, play);
    if (func_80BFBFAC(self, play)) {
        SET_WEEKEVENTREG(WEEKEVENTREG_77_04);
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_ROSA_SISTERS_HEART_PIECE)) {
            Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_4F, -1);
            self->actionFunc = func_80BFC214;
        } else {
            self->actionFunc = func_80BFC2F4;
            SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_ROSA_SISTERS_HEART_PIECE);
        }
        self->actor.csId = self->csIdList[1];
    }
}

void func_80BFC674(EnRz* self, PlayState* play) {
    EnRz_UpdateSkelAnime(self, play);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = func_80BFC608;
        if (Player_GetMask(play) == PLAYER_MASK_KAMARO) {
            Message_StartTextbox(play, 0x2925, &self->actor);
        } else {
            Message_StartTextbox(play, 0x2924, &self->actor);
        }
    } else if (EnRz_CanTalk(self, play)) {
        Actor_OfferTalk(&self->actor, play, 120.0f);
    }
}

void func_80BFC728(EnRz* self, PlayState* play) {
    EnRz_UpdateSkelAnime(self, play);

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        self->actionFunc = func_80BFC7E0;
        self->actor.textId++;
        if (EN_RZ_GET_SISTER(&self->actor) == EN_RZ_JUDO) {
            if (self->actor.textId >= 0x2920) {
                self->actor.textId = 0x291C;
            }
        } else if (self->actor.textId >= 0x2924) {
            self->actor.textId = 0x2920;
        }
    }
}

void func_80BFC7E0(EnRz* self, PlayState* play) {
    EnRz_UpdateSkelAnime(self, play);

    if (self->timer > 0) {
        self->timer--;
    } else {
        self->actionFunc = EnRz_Walk;
        EnRz_ChangeAnimLoopMorph(play, self, EN_RZ_ANIM_WALKING);
    }

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = func_80BFC728;
        EnRz_ChangeAnimLoopMorph(play, self, EN_RZ_ANIM_THINKING);
        self->actor.speed = 0.0f;
        func_80BFBDFC(play);
    } else if (EnRz_CanTalk(self, play)) {
        Actor_OfferTalk(&self->actor, play, 120.0f);
    }
}
}
