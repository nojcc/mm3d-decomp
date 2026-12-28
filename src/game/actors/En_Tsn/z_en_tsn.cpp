/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tsn/z_en_tsn.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's in
 * EnTsn_Fisherman_Idle: the talk offer needs xzDistToPlayer < 70.0f (mm 150.0f), Player_IsFacingActor within 0x4000
 * (mm 0x3000) and the player within 0x4000 of the fisherman's facing, and offers at 70.0f (mm 160.0f); its inlined
 * EnTsn_Fisherman_SetupTalk adds text 0x1075, once (WEEKEVENTREG_26_02), for a human with the hookshot in its slot
 * (Inventory_GetSlotItem); and EnTsn_GiveSeahorse queues Bombers' Notebook events 0xC6 and 0xC7 (with 0x95) once
 * the seahorse is taken.
 * FUN_002ace88 is mm's EnTsn_Object_WaitForTextboxClose, mm's body: EnTsn_Object_Talk (0x2D14CC) stores it. */
#include "game/actors/En_Tsn/z_en_tsn.h"

extern "C" {

void EnTsn_Seahorse_RemoveFromFishbowl(EnTsn* self, PlayState* play) {
    if (Actor_TextboxIsClosing(&self->actor, play)) {
        Message_StartTextbox(play, 0x107D, NULL);
        Actor_Kill(&self->actor);
    }
}

void EnTsn_GiveSeahorse(EnTsn* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        ENTSN_SET_Z(&self->fisherman->actor, false);
        self->actionFunc = EnTsn_Seahorse_RemoveFromFishbowl;
        Message_BombersNotebookQueueEvent(play, 0xC6, 0x95);
        Message_BombersNotebookQueueEvent(play, 0xC7, 0x95);
    } else {
        Actor_OfferGetItem(&self->actor, play, 0x95, 2000.0f, 1000.0f);
    }
}

void FUN_002ace88(EnTsn* self, PlayState* play) {
    if (Actor_TextboxIsClosing(&self->actor, play)) {
        self->actionFunc = EnTsn_Object_Idle;
    }
}

void EnTsn_Seahorse_Talk(EnTsn* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        self->actionFunc = EnTsn_Seahorse_Idle;
        CutsceneManager_Stop(self->actor.csId);
    }
}

static void EnTsn_Fisherman_SetupTalk(EnTsn* self, PlayState* play) {
    u16 textId;

    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_SEAHORSE)) {
        textId = 0x107E;
    } else if (GET_PLAYER_FORM == PLAYER_FORM_ZORA) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_FISHERMAN_AS_ZORA)) {
            textId = 0x1083;
        } else {
            textId = 0x107F;
        }
    } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_26_02) && (Inventory_GetSlotItem(SLOT_HOOKSHOT) == ITEM_HOOKSHOT) &&
               (GET_PLAYER_FORM == PLAYER_FORM_HUMAN)) {
        SET_WEEKEVENTREG(WEEKEVENTREG_26_02);
        textId = 0x1075;
    } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_FISHERMAN_AS_HUMAN)) {
        textId = 0x1089;
    } else {
        textId = 0x1084;
    }

    Message_StartTextbox(play, textId, &self->actor);
}

void EnTsn_Fisherman_Idle(EnTsn* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = EnTsn_Fisherman_Talk;
        self->flags |= ENTSN_LOOK_AT_PLAYER;
        if (self->actor.textId == 0) {
            EnTsn_Fisherman_SetupTalk(self, play);
        }
    } else {
        s16 yawDiff = ABS_ALT(BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.world.rot.y));

        if ((self->actor.xzDistToPlayer < 70.0f) && Player_IsFacingActor(&self->actor, 0x4000, play) &&
            (yawDiff < 0x4000)) {
            Actor_OfferTalk(&self->actor, play, 70.0f);
            self->flags |= ENTSN_LOOK_AT_PLAYER;
        } else {
            self->flags &= ~ENTSN_LOOK_AT_PLAYER;
        }
    }
    if (ENTSN_GET_Z(&self->actor)) {
        Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 6, 0x1838, 0x64);
    } else {
        Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.home.rot.y, 6, 0x1838, 0x64);
    }
    self->actor.shape.rot.y = self->actor.world.rot.y;
}

void EnTsn_Seahorse_Idle(EnTsn* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = EnTsn_Seahorse_Talk;
        self->flags |= ENTSN_CS_QUEUED;
    } else if (self->actor.isLockedOn) {
        Actor_OfferTalk(&self->actor, play, 1000.0f);
    }
}
}
