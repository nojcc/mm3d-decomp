/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dnh/z_en_dnh.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the skeleton is
 * built from the object's archive (Actor_GetObjectZARInfo, ZARInfo_GetCMBByIndex and FUN_0046bf14) where mm calls
 * SkelAnime_Init, followed by SkelAnime_SetFaceAnimations; the entrance is gCommonData.entrance (mm's
 * gSaveContext.save.entrance). */
#include "game/actors/En_Dnh/z_en_dnh.h"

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
}
