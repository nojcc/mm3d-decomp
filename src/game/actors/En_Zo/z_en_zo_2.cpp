/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Zo/z_en_zo.c: EnZo_Init, the init slot of the actor's profile (0x687734).
 * Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. MM3D's builds the skeleton from the
 * object's archive (Actor_GetObjectZARInfo, ZARInfo_GetCMBByIndex and FUN_004c3b88, no animation) where mm calls
 * SkelAnime_InitFlex, and sets bit 3 of unk_020[0]; EnZo_ChangeAnim is static and inlined, its table holds animation
 * indices and Animation_GetLastFrame and Animation_Change are FUN_00240c08 and FUN_0046bf8c; it sets gravity before
 * actionFunc, and takes the path index from thisx where mm writes &this->actor (the same pointer). sAnimationInfo,
 * sCylinderInit, sColChkInfoInit and sDamageTable are not from C yet (externs). */
#include "game/actors/En_Zo/z_en_zo.h"

extern "C" {

static s32 EnZo_ChangeAnim(SkelAnime* skelAnime, s16 animIndex) {
    s16 endFrame;
    s32 didChange = false;

    if ((animIndex > ENZO_ANIM_NONE) && (animIndex < ENZO_ANIM_MAX)) {
        didChange = true;
        endFrame = sEnZoAnimationInfo[animIndex].frameCount;
        if (endFrame < 0) {
            endFrame = FUN_00240c08(skelAnime, (struct AnimationHeader*)sEnZoAnimationInfo[animIndex].animation);
        }
        FUN_0046bf8c(skelAnime, (struct AnimationHeader*)sEnZoAnimationInfo[animIndex].animation,
                     sEnZoAnimationInfo[animIndex].playSpeed, sEnZoAnimationInfo[animIndex].startFrame, endFrame,
                     sEnZoAnimationInfo[animIndex].mode, sEnZoAnimationInfo[animIndex].morphFrames);
    }
    return didChange;
}

void EnZo_Init(Actor* thisx, PlayState* play) {
    EnZo* self = (EnZo*)thisx;
    s32 pad;

    ActorShape_Init(&self->actor.shape, 0.0f, NULL, 0.0f);
    self->zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_004c3b88(self->zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(self->zarInfo, 0, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)-1, self->jointTable, self->morphTable, ZORA_LIMB_MAX);
    self->actor.unk_020[0] |= 8;
    EnZo_ChangeAnim(&self->skelAnime, ENZO_ANIM_IDLE);

    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->actor, &sEnZoCylinderInit);
    CollisionCheck_SetInfo2(&self->actor.colChkInfo, &sEnZoDamageTable, &sEnZoColChkInfoInit);

    self->path = FUN_00333eb4(play, ENZO_GET_PATH_INDEX(thisx), ENZO_PATH_INDEX_NONE);
    Actor_SetScale(&self->actor, 0.01f);
    self->actor.gravity = -4.0f;
    self->actionFunc = EnZo_Walk;
}
}
