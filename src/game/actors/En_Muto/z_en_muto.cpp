/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Muto/z_en_muto.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. EnMuto_Idle inlines
 * EnMuto_SetupDialogue (static). FUN_0030b724 (mm's EnMuto_SetupIdle) calls EnMuto_ChangeAnim (0x2F64E8) where mm calls
 * the file's own ChangeAnim; the list paired 0x30B724 with EnFish2's func_80B2938C.
 * FUN_00363098 is mm's EnMuto_Destroy, by the destroy slot of the actor's profile at 0x67EFAC (named FUN_: other
 * functions share its code shape). MM3D's also frees the skeleton (FUN_001fd148, 0x3630BC). */
#include "game/actors/En_Muto/z_en_muto.h"

extern "C" {

static void EnMuto_SetupDialogue(EnMuto* self, PlayState* play) {
    if (!self->isInMayorsRoom) {
        self->yawTowardsTarget = 0;
    }

    if (self->targetActor != NULL) {
        self->shouldSetHeadRotation = true;
        self->cutsceneState = 1;
        Actor_ChangeFocus(self->targetActor, play, self->targetActor);
    }

    self->isInDialogue = true;
    self->actionFunc = EnMuto_InDialogue;
}

void EnMuto_Idle(EnMuto* self, PlayState* play) {
    self->actor.textId = sTextIds[self->textIdIndex];

    if (!self->isInMayorsRoom) {
        Player* player = GET_PLAYER(play);

        if (player->transformation == PLAYER_FORM_DEKU) {
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_88_08)) {
                self->actor.textId = 0x62C;
            } else {
                self->actor.textId = 0x62B;
            }
        }
    }

    if (!self->isInMayorsRoom && (Player_GetMask(play) == PLAYER_MASK_KAFEIS_MASK)) {
        self->actor.textId = 0x2363;
    }

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        EnMuto_SetupDialogue(self, play);
        return;
    }

    if (!self->isInMayorsRoom) {
        s16 yawRotToPlayer = ABS_ALT(BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.world.rot.y));

        self->yawTowardsTarget = self->actor.yawTowardsPlayer;
        if (yawRotToPlayer > 0x2890) {
            return;
        }
    } else {
        self->textIdIndex = 0;
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_ATTENDED_MAYOR_MEETING)) {
            self->textIdIndex = 1;
        }
        if (Player_GetMask(play) == PLAYER_MASK_COUPLE) {
            self->textIdIndex = 4;
        }

        if (self->cutsceneState == 1) {
            EnMuto_SetupDialogue(self, play);
            return;
        }
    }

    Actor_OfferTalk(&self->actor, play, 80.0f);
}

void FUN_0030b724(EnMuto* self) {
    EnMuto_ChangeAnim(self, 0);
    self->isInDialogue = false;
    self->actionFunc = EnMuto_Idle;
}

void FUN_00363098(Actor* thisx, PlayState* play) {
    EnMuto* self = (EnMuto*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
