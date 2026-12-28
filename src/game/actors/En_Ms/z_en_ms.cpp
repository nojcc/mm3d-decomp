/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ms/z_en_ms.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the actor's parent, which MM3D
 * clears once the talk starts. EnMs_Wait reads the beans with Inventory_GetSlotItem(ITEM_MAGIC_BEANS) (the slot
 * index is the item id, 0x0A) and, once the talk is accepted, calls FUN_00169074 and FUN_00169118(base, 0, 4, 1)
 * before the action change. EnMs_Update sets the focus at 20, the lock-on arrow at 500 and the scale at
 * 0.015, and steps the skeleton with FUN_004cfab0. Its cylinder test is FUN_002130a4.
 * FUN_002e5074 (mm's EnMs_Destroy) frees the skeleton after the collider (0x2E5098). */
#include "game/actors/En_Ms/z_en_ms.h"

extern "C" {

void EnMs_TalkAfterPurchase(EnMs* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_ContinueTextbox(play, 0x936);
        self->actor.parent = NULL;
        self->actionFunc = EnMs_Talk;
    } else {
        Actor_OfferTalkExchange(&self->actor, play, self->actor.xzDistToPlayer, self->actor.playerHeightRel,
                                PLAYER_IA_MINUS1);
    }
}

void EnMs_Sell(EnMs* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.textId = 0;
        Actor_OfferTalkExchange(&self->actor, play, self->actor.xzDistToPlayer, self->actor.playerHeightRel,
                                PLAYER_IA_NONE);
        self->actionFunc = EnMs_TalkAfterPurchase;
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_MAGIC_BEANS, self->actor.xzDistToPlayer, self->actor.playerHeightRel);
    }
}

void EnMs_Talk(EnMs* self, PlayState* play) {
    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_DONE:
            if (Message_ShouldAdvance(play)) {
                self->actionFunc = EnMs_Wait;
            }
            break;

        case TEXT_STATE_EVENT:
            if (Message_ShouldAdvance(play)) {
                Message_CloseTextbox(play);
                Actor_OfferGetItem(&self->actor, play, GI_MAGIC_BEANS, self->actor.xzDistToPlayer,
                                   self->actor.playerHeightRel);
                self->actionFunc = EnMs_Sell;
            }
            break;

        case TEXT_STATE_CHOICE:
            if (Message_ShouldAdvance(play)) {
                switch (Message_GetChoiceIndex()) {
                    case 0: // yes
                        Message_CloseTextbox(play);
                        if (gCommonData.save.rupees < 10) {
                            Audio_PlaySfx(NA_SE_SY_ERROR);
                            Message_ContinueTextbox(play, 0x935);
                        } else if (Inventory_GetAmmo(ITEM_MAGIC_BEANS) >= 20) {
                            Audio_PlaySfx(NA_SE_SY_ERROR);
                            Message_ContinueTextbox(play, 0x937);
                        } else {
                            Audio_PlaySfx_MessageDecide();
                            Actor_OfferGetItem(&self->actor, play, GI_MAGIC_BEANS, 90.0f, 10.0f);
                            Rupees_ChangeBy(-10);
                            self->actionFunc = EnMs_Sell;
                        }
                        break;

                    case 1: // no
                    default:
                        Audio_PlaySfx_MessageCancel();
                        Message_ContinueTextbox(play, 0x934);
                        break;
                }
            }
            break;

        default:
            break;
    }
}

void EnMs_Wait(EnMs* self, PlayState* play) {
    s16 yawDiff = self->actor.yawTowardsPlayer - self->actor.shape.rot.y;

    if (Inventory_GetSlotItem(ITEM_MAGIC_BEANS) == ITEM_NONE) {
        self->actor.textId = 0x92E;
    } else {
        self->actor.textId = 0x932;
    }

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        FUN_00169118(FUN_00169074(), 0, 4, 1);
        self->actionFunc = EnMs_Talk;
    } else if ((self->actor.xzDistToPlayer < 90.0f) && (ABS_ALT(yawDiff) < 0x2000)) {
        Actor_OfferTalk(&self->actor, play, 90.0f);
    }
}

#ifdef NON_MATCHING
// 2 words off: the prologue moves play into r5 before self into r4. The game moves self first.
void EnMs_Update(Actor* thisx, PlayState* play) {
    EnMs* self = (EnMs*)thisx;

    Actor_SetFocus(&self->actor, 20.0f);
    self->actor.lockOnArrowOffset = 500.0f;
    Actor_SetScale(&self->actor, 0.015f);
    FUN_004cfab0(&self->skelAnime);
    self->actionFunc(self, play);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}
#endif

void FUN_002e5074(Actor* thisx, PlayState* play) {
    EnMs* self = (EnMs*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
