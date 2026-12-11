/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ru/z_en_ru.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. MM3D's EnRu_Init builds the
 * skeleton from the object's archive (Actor_GetObjectZARInfo, ZARInfo_GetCMBByIndex and FUN_004c3b88, no animation)
 * where mm calls SkelAnime_InitFlex, and sets bit 3 of unk_020[0]; EnRu_ChangeAnim is static and inlined, its table
 * holds animation indices and Animation_GetLastFrame and Animation_Change are FUN_00240c08 and FUN_0046bf8c; it sets
 * gravity before actionFunc. sAnimationInfo, sCylinderInit, sColChkInfoInit and sDamageTable are not from C yet
 * (externs).
 */
#include "game/actors/En_Ru/z_en_ru.h"

extern "C" {

static s32 EnRu_ChangeAnim(SkelAnime* skelAnime, s16 animIndex) {
    s16 endFrame;
    s32 didAnimChange = false;

    if ((animIndex > ADULT_RUTO_ANIM_NONE) && (animIndex < ADULT_RUTO_ANIM_MAX)) {
        endFrame = sEnRuAnimationInfo[animIndex].frameCount;

        didAnimChange = true;
        if (endFrame < 0) {
            endFrame = FUN_00240c08(skelAnime, (struct AnimationHeader*)sEnRuAnimationInfo[animIndex].animation);
        }

        FUN_0046bf8c(skelAnime, (struct AnimationHeader*)sEnRuAnimationInfo[animIndex].animation,
                     sEnRuAnimationInfo[animIndex].playSpeed, sEnRuAnimationInfo[animIndex].startFrame, endFrame,
                     sEnRuAnimationInfo[animIndex].mode, sEnRuAnimationInfo[animIndex].morphFrames);
    }

    return didAnimChange;
}

void EnRu_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    EnRu* self = (EnRu*)thisx;

    ActorShape_Init(&self->actor.shape, 0.0f, NULL, 0.0f);
    self->zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_004c3b88(self->zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(self->zarInfo, 0, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)-1, self->jointTable, self->morphTable, RU2_LIMB_MAX);
    self->actor.unk_020[0] |= 8;
    EnRu_ChangeAnim(&self->skelAnime, ADULT_RUTO_ANIM_IDLE);
    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->actor, &sEnRuCylinderInit);
    CollisionCheck_SetInfo2(&self->actor.colChkInfo, &sEnRuDamageTable, &sEnRuColChkInfoInit);

    self->path = FUN_00333eb4(play, RU_GET_PATH_INDEX(thisx), RU_PATH_INDEX_NONE);
    Actor_SetScale(&self->actor, 0.01f);
    self->actor.gravity = -4.0f;
    self->actionFunc = EnRu_DoNothing;
}
}
