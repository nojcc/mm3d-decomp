/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sth/z_en_sth.c:
 * EnSth_OceansideSpiderHouseIdle and EnSth_SwampSpiderHouseIdle, which call EnSth_ChangeAnim (z_en_sth.cpp) out of
 * line, where armcc would inline it in one unit. Function bodies as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and MM3D's SkelAnime_Update, FUN_004cfab0. EnSth_CanSpeakToPlayer,
 * EnSth_GetInitialOceansideSpiderHouseText and EnSth_GetInitialSwampSpiderHouseText are static because MM3D inlines
 * them. INV_CONTENT(ITEM_MASK_TRUTH) is func_001F3D5C(ITEM_MASK_TRUTH).
 */
#include "game/actors/En_Sth/z_en_sth.h"

extern "C" {

static s32 EnSth_CanSpeakToPlayer(EnSth* self, PlayState* play) {
    if ((self->actor.xzDistToPlayer < 100.0f) && Player_IsFacingActor(&self->actor, 0x3000, play) &&
        Actor_IsFacingPlayer(&self->actor, 0x2000)) {
        return true;
    } else {
        return false;
    }
}

static void EnSth_GetInitialOceansideSpiderHouseText(EnSth* self, PlayState* play) {
    u16 nextTextId;
    s32 day = CURRENT_DAY - 1;

    if (day < 0) {
        day = 0;
    }

    if (self->sthFlags & STH_FLAG_OCEANSIDE_SPIDER_HOUSE_GREET) {
        s32 pad;

        nextTextId = sSthFirstOceansideSpiderHouseGreet2TextIds[day];
        if (day == 2) {
            EnSth_ChangeAnim(self, STH_ANIM_LOOK_AROUND);
        }
    } else {
        nextTextId = sSthFirstOceansideSpiderHouseGreet1TextIds[day];
    }
    Message_StartTextbox(play, nextTextId, &self->actor);
}

void EnSth_OceansideSpiderHouseIdle(EnSth* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        EnSth_GetInitialOceansideSpiderHouseText(self, play);
        self->actionFunc = EnSth_HandleOceansideSpiderHouseConversation;
    } else if (EnSth_CanSpeakToPlayer(self, play)) {
        Actor_OfferTalk(&self->actor, play, 110.0f);
    }
}

static void EnSth_GetInitialSwampSpiderHouseText(EnSth* self, PlayState* play) {
    u16 nextTextId;

    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_34_10)) {
        nextTextId = 0x903; // (does not exist)
        EnSth_ChangeAnim(self, STH_ANIM_TALK);
    } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_34_20)) {
        nextTextId = 0x90F; // (does not exist)
        EnSth_ChangeAnim(self, STH_ANIM_TALK);
    } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_MASK_OF_TRUTH)) {
        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_SWAMP_SPIDER_HOUSE_MAN)) {
            nextTextId = 0x91B; // As soon as I calm down, getting rid of it
        } else {
            nextTextId = 0x918; // I've had enough of this, going home
        }
        EnSth_ChangeAnim(self, STH_ANIM_TALK);
    } else if (Inventory_GetSkullTokenCount(play->sceneNum) >= SPIDER_HOUSE_TOKENS_REQUIRED) {
        if (func_001F3D5C(ITEM_MASK_TRUTH) == ITEM_MASK_TRUTH) {
            self->sthFlags |= STH_FLAG_SWAMP_SPIDER_HOUSE_SAVED;
            nextTextId = 0x919; // I've been saved!
        } else {
            nextTextId = 0x916; // I've been saved! (Duplicate)
        }
    } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_34_02)) {
        nextTextId = 0x8FF; // (does not exist)
    } else {
        nextTextId = 0x8FC; // (does not exist)
        SET_WEEKEVENTREG(WEEKEVENTREG_34_02);
    }

    Message_StartTextbox(play, nextTextId, &self->actor);
}

void EnSth_SwampSpiderHouseIdle(EnSth* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        EnSth_GetInitialSwampSpiderHouseText(self, play);
        self->actionFunc = EnSth_HandleSwampSpiderHouseConversation;
    } else if (EnSth_CanSpeakToPlayer(self, play)) {
        self->actor.textId = 0;
        Actor_OfferTalk(&self->actor, play, 110.0f);
    }
}
}
