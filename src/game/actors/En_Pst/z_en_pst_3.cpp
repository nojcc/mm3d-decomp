/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pst/z_en_pst.c.
 * EnPst_Init is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Pst/z_en_pst.h"

extern "C" {

#ifdef NON_MATCHING
// Calls that take the whole actor take thisx. MM3D's: the skeleton comes from the object's archive. About 18 words off:
// the registers of the skeleton's tables (0x327FD8), and how the last flag's address is formed (0x328090).
void EnPst_Init(Actor* thisx, PlayState* play) {
    EnPst* self = (EnPst*)thisx;
    ZARInfo* zarInfo;

    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 18.0f * 0.7f);
    zarInfo = Actor_GetObjectZARInfo(thisx, play);
    FUN_004c3b88(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C, NULL,
                 self->jointTable, self->morphTable, 2);
    Collider_InitAndSetCylinder(play, &self->collider, thisx, &D_00681B90);
    CollisionCheck_SetInfo2(&self->actor.colChkInfo, DamageTable_Get(0x16), &D_00681BC8);
    SubS_SetOfferMode(&self->stateFlags, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
    SubS_ChangeAnimationByInfoS(&self->skelAnime, D_00681BD4, 0);
    self->actor.attentionRangeType = ATTENTION_RANGE_0;
    Actor_SetScale(thisx, 0.02f);
    self->actionFunc = EnPst_FollowSchedule;
    Actor_UpdateBgCheckInfo(play, thisx, 0.0f, 0.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);
    self->actor.unk_020[0] |= 8;
    self->actor.cullingVolumeDistance = 2100.0f;
    self->actor.cullingVolumeScale = 50.0f;
}
#endif
}
