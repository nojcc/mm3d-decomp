/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tg/z_en_tg.c.
 * EnTg_Init with MM3D's skeleton setup and ten models for the hearts. */
#include "game/actors/En_Tg/z_en_tg.h"

extern "C" {

#ifdef NON_MATCHING
// 14 words off: the order of the function's first loads (0x2E86E0).
void EnTg_Init(Actor* thisx, PlayState* play) {
    EnTg* self = (EnTg*)thisx;
    ZARInfo* zarInfo;
    s32 i;

    ActorShape_Init(&self->actor.shape, 0.0f, NULL, 0.0f);
    zarInfo = Actor_GetObjectZARInfo(thisx, play);
    FUN_004c3b88(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 1, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)8, self->jointTable, self->morphTable, HONEY_AND_DARLING_LIMB_MAX);

    for (i = 0; i < ARRAY_COUNT(self->models); i++) {
        self->models[i] = FUN_00203a30(thisx, play, 1, 0x87, 1);
    }

    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnTgAnimationInfo, 0);
    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, thisx, &sEnTgCylinderInit);
    CollisionCheck_SetInfo2(&self->actor.colChkInfo, &sEnTgDamageTable, &sEnTgColChkInfoInit);
    Actor_SetScale(thisx, 0.01f);
    self->actionFunc = FUN_0026128c;
    self->actor.gravity = -4.0f;
}
#endif
}
