/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sth/z_en_sth.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's SkelAnime_Update,
 * FUN_004cfab0; EnSth_GetInitialPanicText is static because MM3D inlines it.
 * EnSth_Init has no mask of truth object slot (mm's Object_GetSlot(OBJECT_MASK_TRUTH)), sets the terminal velocity
 * and gravity before sthFlags and animIndex, gives the moon-looking man cullingVolumeDistance 1200 (mm's 800) and
 * a cullingVolumeScale of 60 and cullingVolumeDownward of 100 of its own, and reads two fields through `thisx`.
 * MM3D's Oceanside checks both read WEEKEVENTREG_OCEANSIDE_SPIDER_HOUSE_COLLECTED_REWARD (13, 0x80), where mm's
 * first reads WEEKEVENTREG_OCEANSIDE_SPIDER_HOUSE_BUYER_MOVED_IN (13, 0x20).
 */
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

void EnSth_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    EnSth* self = (EnSth*)thisx;
    s32 objectSlot;

    // this actor can draw two separate bodies that use different objects
    if (STH_GET_SWAMP_BODY(&self->actor)) {
        objectSlot = Object_GetSlot(&play->objectCtx, OBJECT_AHG);
    } else {
        objectSlot = Object_GetSlot(&play->objectCtx, OBJECT_STH);
    }
    self->mainObjectSlot = objectSlot;

    Actor_SetScale(&self->actor, 0.01f);
    Collider_InitAndSetCylinder(play, &self->collider, &self->actor, &sEnSthCylinderInit);
    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 36.0f);

    self->actor.terminalVelocity = -9.0f;
    self->actor.gravity = -1.0f;
    self->sthFlags = 0; // clear
    self->animIndex = STH_ANIM_MAX;

    switch (STH_GET_TYPE(&self->actor)) {
        case 1:
            if (play->actorCtx.flags & ACTORCTX_FLAG_TELESCOPE_ON) {
                thisx->flags |= (ACTOR_FLAG_UPDATE_CULLING_DISABLED | ACTOR_FLAG_DRAW_CULLING_DISABLED);
                self->actionFunc = EnSth_DefaultIdle;
            } else {
                Actor_Kill(&self->actor);
                return;
            }
            break;

        case 2:
            if (Inventory_GetSkullTokenCount(play->sceneNum) >= SPIDER_HOUSE_TOKENS_REQUIRED) {
                self->actionFunc = EnSth_SwampSpiderHouseIdle;
            } else {
                Actor_Kill(&self->actor);
            }
            self->actor.textId = 0;
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_MASK_OF_TRUTH) ||
                !CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_SWAMP_SPIDER_HOUSE_MAN)) {
                self->sthFlags |= STH_FLAG_DRAW_MASK_OF_TRUTH;
            }
            break;

        case 3: // South Clock Town
            if ((gCommonData.save.skullTokenCount & 0xFFFF) >= SPIDER_HOUSE_TOKENS_REQUIRED) {
                Actor_Kill(&self->actor);
                return;
            }

            self->actionFunc = EnSth_MoonLookingIdle;
            self->sthFlags |= STH_FLAG_DISABLE_HEAD_TRACK;
            self->actor.cullingVolumeDistance = 1200.0f;
            self->actor.cullingVolumeScale = 60.0f;
            self->actor.cullingVolumeDownward = 100.0f;
            thisx->attentionRangeType = ATTENTION_RANGE_3;
            break;

        case 4:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_OCEANSIDE_SPIDER_HOUSE_COLLECTED_REWARD)) {
                Actor_Kill(&self->actor);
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
                Actor_Kill(&self->actor);
                return;
            }
            self->actionFunc = EnSth_PanicIdle;
            self->actor.textId = 0;
            self->sthFlags |= STH_FLAG_DISABLE_HEAD_TRACK;
            break;

        default:
            self->actionFunc = EnSth_DefaultIdle;
            break;
    }
}
}
