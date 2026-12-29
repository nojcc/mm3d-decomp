/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sth/z_en_sth.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's SkelAnime_Update,
 * FUN_004cfab0; EnSth_GetInitialPanicText is static because MM3D inlines it.
 * EnSth_Init has no mask of truth object slot (mm's Object_GetSlot(OBJECT_MASK_TRUTH)), sets the terminal velocity
 * and gravity before sthFlags and animIndex, gives the moon-looking man cullingVolumeDistance 1200 (mm's 800) and
 * a cullingVolumeScale of 60 and cullingVolumeDownward of 100 of its own.
 * MM3D's Oceanside checks both read WEEKEVENTREG_OCEANSIDE_SPIDER_HOUSE_COLLECTED_REWARD (13, 0x80), where mm's
 * first reads WEEKEVENTREG_OCEANSIDE_SPIDER_HOUSE_BUYER_MOVED_IN (13, 0x20).
 * The functions after EnSth_Init are mm's too (z_en_sth_2.cpp has the two that call EnSth_ChangeAnim out of
 * line). sAnimations is sEnSthAnimations, animation indices (bytes), so EnSth_ChangeAnim passes the index to
 * Animation_GetLastFrame as FUN_00240c08(&skelAnime, index) and Animation_Change as FUN_0046bf8c, and checks
 * `animIndex > STH_ANIM_NONE` as mm does. FUN_00310554 is mm's EnSth_HandleMoonLookingConversation (it sets
 * EnSth_MoonLookingIdle; byte-identical to EnSth_HandlePanicConversation but for that literal, so the name waits
 * for evidence), without mm's `headRot.x = -0x1388` at its end.
 * FUN_0032a084 is mm's EnSth_Destroy, by the destroy slot of the actor's profile (named FUN_: other functions share
 * its code shape). MM3D's also frees the skeleton (FUN_001fd148, 0x32A0A4). FUN_0058909c is mm's EnSth_DefaultIdle,
 * the action EnSth_Init sets (named FUN_: other actions share its code shape); its SkelAnime_Update is FUN_004cfab0. */
#include "game/actors/En_Sth/z_en_sth.h"

extern "C" {

static void EnSth_GetInitialPanicText(EnSth* self, PlayState* play) {
    s32 day = CURRENT_DAY - 1;
    u16 nextTextId;

    if (day < 0) {
        day = 0;
    }
    nextTextId = sSthOceanspiderhousePanicText[day];

    Message_StartTextbox(play, nextTextId, &self->actor);
}

void EnSth_PanicIdle(EnSth* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        EnSth_GetInitialPanicText(self, play);
        self->actionFunc = EnSth_HandlePanicConversation;
    } else if ((self->actor.xzDistToPlayer < 100.0f) && Player_IsFacingActor(&self->actor, 0x3000, play)) {
        Actor_OfferTalk(&self->actor, play, 110.0f);
    }
}

#ifdef NON_MATCHING
// About 12 words off. It matches with thisx and self mixed, which is steering (CONTRIBUTING section 6).
void EnSth_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    EnSth* self = (EnSth*)thisx;
    s32 objectSlot;

    // this actor can draw two separate bodies that use different objects
    if (STH_GET_SWAMP_BODY(thisx)) {
        objectSlot = Object_GetSlot(&play->objectCtx, OBJECT_AHG);
    } else {
        objectSlot = Object_GetSlot(&play->objectCtx, OBJECT_STH);
    }
    self->mainObjectSlot = objectSlot;

    Actor_SetScale(thisx, 0.01f);
    Collider_InitAndSetCylinder(play, &self->collider, thisx, &sEnSthCylinderInit);
    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 36.0f);

    self->actor.terminalVelocity = -9.0f;
    self->actor.gravity = -1.0f;
    self->sthFlags = 0; // clear
    self->animIndex = STH_ANIM_MAX;

    switch (STH_GET_TYPE(thisx)) {
        case 1:
            if (play->actorCtx.flags & ACTORCTX_FLAG_TELESCOPE_ON) {
                self->actor.flags |= (ACTOR_FLAG_UPDATE_CULLING_DISABLED | ACTOR_FLAG_DRAW_CULLING_DISABLED);
                self->actionFunc = FUN_0058909c;
            } else {
                Actor_Kill(thisx);
                return;
            }
            break;

        case 2:
            if (Inventory_GetSkullTokenCount(play->sceneNum) >= SPIDER_HOUSE_TOKENS_REQUIRED) {
                self->actionFunc = EnSth_SwampSpiderHouseIdle;
            } else {
                Actor_Kill(thisx);
            }
            self->actor.textId = 0;
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_MASK_OF_TRUTH) ||
                !CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_SWAMP_SPIDER_HOUSE_MAN)) {
                self->sthFlags |= STH_FLAG_DRAW_MASK_OF_TRUTH;
            }
            break;

        case 3: // South Clock Town
            if ((gCommonData.save.skullTokenCount & 0xFFFF) >= SPIDER_HOUSE_TOKENS_REQUIRED) {
                Actor_Kill(thisx);
                return;
            }

            self->actionFunc = EnSth_MoonLookingIdle;
            self->sthFlags |= STH_FLAG_DISABLE_HEAD_TRACK;
            self->actor.cullingVolumeDistance = 1200.0f;
            self->actor.cullingVolumeScale = 60.0f;
            self->actor.cullingVolumeDownward = 100.0f;
            self->actor.attentionRangeType = ATTENTION_RANGE_3;
            break;

        case 4:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_OCEANSIDE_SPIDER_HOUSE_COLLECTED_REWARD)) {
                Actor_Kill(thisx);
                return;
            }
            self->actor.textId = 0;
            self->actionFunc = EnSth_OceansideSpiderHouseIdle;
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_OCEANSIDE_SPIDER_HOUSE_COLLECTED_REWARD)) {
                self->sthFlags |= STH_FLAG_OCEANSIDE_SPIDER_HOUSE_GREET;
            }
            break;

        case 5:
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_OCEANSIDE_SPIDER_HOUSE_COLLECTED_REWARD) ||
                (Inventory_GetSkullTokenCount(play->sceneNum) < SPIDER_HOUSE_TOKENS_REQUIRED)) {
                Actor_Kill(thisx);
                return;
            }
            self->actionFunc = EnSth_PanicIdle;
            self->actor.textId = 0;
            self->sthFlags |= STH_FLAG_DISABLE_HEAD_TRACK;
            break;

        default:
            self->actionFunc = FUN_0058909c;
            break;
    }
}
#endif

void EnSth_HandlePanicConversation(EnSth* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        self->actionFunc = EnSth_PanicIdle;
        Message_CloseTextbox(play);
    }
}

void EnSth_ChangeAnim(EnSth* self, s16 animIndex) {
    if ((animIndex > STH_ANIM_NONE) && (animIndex < STH_ANIM_MAX) && (animIndex != self->animIndex)) {
        FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)sEnSthAnimations[animIndex], 1.0f, 0.0f,
                     FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)sEnSthAnimations[animIndex]),
                     ANIMMODE_LOOP, -5.0f);
        self->animIndex = animIndex;
    }
}

void FUN_00310554(EnSth* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        self->actionFunc = EnSth_MoonLookingIdle;
        Message_CloseTextbox(play);
    }
}

void EnSth_TalkAfterSwampSpiderHouseGiveMask(EnSth* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = EnSth_HandleSwampSpiderHouseConversation;
        SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_MASK_OF_TRUTH);
        Message_StartTextbox(play, 0x918, &self->actor); // I've had enough of this, going home
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
    }
}

void EnSth_UpdateOceansideSpiderHouseWaitForTokens(Actor* thisx, PlayState* play) {
    EnSth* self = (EnSth*)thisx;

    if (Inventory_GetSkullTokenCount(play->sceneNum) >= SPIDER_HOUSE_TOKENS_REQUIRED) {
        self->actor.update = EnSth_Update;
        self->actor.draw = EnSth_Draw;
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    }
}

void FUN_0032a084(Actor* thisx, PlayState* play) {
    EnSth* self = (EnSth*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}

void FUN_0058909c(EnSth* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
}

#ifdef NON_MATCHING
// 5 words off: the registers of params (0x3A8128) and of the 0 on the stack (0x3A8158). MM3D sets two materials'
// colours where mm sets segments, and shows or hides joint 2 for the mask of truth.
void EnSth_Draw(Actor* thisx, PlayState* play) {
    EnSth* self = (EnSth*)thisx;

    FUN_0020cc84(&self->skelAnime, 0, 0, 0.0f, 180.0f / 255.0f, 110.0f / 255.0f, 1.0f, 0);
    FUN_0020cc84(&self->skelAnime, 1, 1, 90.0f / 255.0f, 110.0f / 255.0f, 130.0f / 255.0f, 1.0f, 0);

    Model* model = self->skelAnime.model;

    if (STH_GET_SWAMP_BODY(&self->actor)) {
        if (self->sthFlags & STH_FLAG_DRAW_MASK_OF_TRUTH) {
            FUN_0021aa04(model, 2);
        } else {
            FUN_0021aa14(model, 2);
        }
    }

    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002f0b70, FUN_002bd3c0, &self->actor, 0);
}
#endif
}
