/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dnh/z_en_dnh.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the skeleton is
 * built from the object's archive (Actor_GetObjectZARInfo, ZARInfo_GetCMBByIndex and FUN_0046bf14) where mm calls
 * SkelAnime_Init, followed by SkelAnime_SetFaceAnimations; the entrance is gCommonData.entrance (mm's
 * gSaveContext.save.entrance).
 * EnDnh_Update inlines the talk and blink helpers. The offer mask is 7, the blink delay is FUN_001f7488(30, 30),
 * and the offer ranges are 75 and 30 (mm's 60 and 30). */
#include "game/actors/En_Dnh/z_en_dnh.h"

#define ENDNH_OFFER_MASK 7

extern "C" {

void EnDnh_Init(Actor* thisx, PlayState* play) {
    EnDnh* self = (EnDnh*)thisx;
    ZARInfo* zarInfo;

    ActorShape_Init(&self->actor.shape, 0.0f, NULL, 0.0f);
    zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_0046bf14(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)-1, self->jointTable, self->morphTable, KOUME_KIOSK_LIMB_MAX);
    SkelAnime_SetFaceAnimations(self->faceAnims, &self->skelAnime, 0, -1, -1);
    SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnDnhAnimationInfo, ENDNH_ANIM_HEAD_MOVING);
    self->actor.shape.yOffset = 1100.0f;

    if (gCommonData.entrance != ENTRANCE(TOURIST_INFORMATION, 1)) {
        SubS_SetOfferMode(&self->unk18C, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
        self->unk198 = 0;
    } else {
        SubS_SetOfferMode(&self->unk18C, SUBS_OFFER_MODE_AUTO, SUBS_OFFER_MODE_MASK);
        self->unk198 = CHECK_EVENTINF(EVENTINF_35) ? 2 : 1;
    }

    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_SAVED_KOUME)) {
        self->actor.draw = NULL;
    }

    self->msgScriptCallback = func_80A50D40;
    self->msgScriptPos = 0;
    self->actionFunc = EnDnh_DoNothing;
}

#ifdef NON_MATCHING
// 26 words off, the same length. The game keeps the actor in r5 and the 0x400 base in r4; armcc swaps them, and the
// inlined script pointer comes back in r0 where the game keeps it in r1.
static MsgScript* EnDnh_GetMsgScript(EnDnh* self) {
    switch (self->unk198) {
        case 1:
            return D_80A51384;

        case 2:
            return D_80A5138C;

        default:
            return D_80A51250;
    }
}

static void EnDnh_Blink(EnDnh* self) {
    if (DECR(self->blinkTimer) == 0) {
        self->eyeTexIndex++;
        if (self->eyeTexIndex >= 4) {
            self->blinkTimer = FUN_001f7488(30, 30);
            self->eyeTexIndex = 0;
        }
    }
}

void EnDnh_Update(Actor* thisx, PlayState* play) {
    EnDnh* self = (EnDnh*)thisx;

    if (((self->unk18C & ENDNH_OFFER_MASK) != SUBS_OFFER_MODE_NONE) &&
        Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        SubS_SetOfferMode(&self->unk18C, SUBS_OFFER_MODE_NONE, ENDNH_OFFER_MASK);
        self->msgScript = EnDnh_GetMsgScript(self);
        self->actionFunc = func_80A50F38;
    }
    self->actionFunc(self, play);
    EnDnh_Blink(self);
    SkelAnime_Update(&self->skelAnime);
    SubS_Offer(&self->actor, play, 75.0f, 30.0f, PLAYER_IA_NONE, (SubSOfferMode)(self->unk18C & ENDNH_OFFER_MASK));
    Actor_SetFocus(&self->actor, 26.0f);
}
#endif
}
