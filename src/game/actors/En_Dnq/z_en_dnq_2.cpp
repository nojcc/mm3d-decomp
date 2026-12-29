/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dnq/z_en_dnq.c.
 * EnDnq_Init with MM3D's skeleton setup. */
#include "game/actors/En_Dnq/z_en_dnq.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: the skeleton comes from the object's archive, and the cutscene's id from the name at 0x6244C4. 4 words off:
// the registers of FUN_004c3b88's arguments (0x31EC44).
void EnDnq_Init(Actor* thisx, PlayState* play) {
    EnDnq* self = (EnDnq*)thisx;
    ZARInfo* zarInfo;

    ActorShape_Init(&self->actor.shape, 0.0f, NULL, 14.0f);
    zarInfo = Actor_GetObjectZARInfo(thisx, play);
    FUN_004c3b88(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)-1, self->jointTable, self->morphTable, DEKU_KING_LIMB_MAX);
    self->animIndex = -1;
    FUN_002b4f14(self, 0);
    Collider_InitAndSetCylinder(play, &self->collider, thisx, &sEnDnqCylinderInit);
    CollisionCheck_SetInfo2(&self->actor.colChkInfo, DamageTable_Get(0x16), &sEnDnqColChkInfoInit);
    Actor_SetScale(thisx, 0.02f);
    self->actor.attentionRangeType = ATTENTION_RANGE_1;
    self->unk_386 = 0;
    self->unk_37C = 0;
    SubS_SetOfferMode(&self->unk_37C, SUBS_OFFER_MODE_ONSCREEN, 7);
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_09_80)) {
        self->unk_3A4 = 1;
    } else {
        self->unk_3A4 = 0;
    }
    self->unk_FC2 = FUN_001b2468(D_006244C4, play);
    self->validationFunc = FUN_0052c3e0;
    self->actionFunc = func_80A52DC8;
}
#endif
}
