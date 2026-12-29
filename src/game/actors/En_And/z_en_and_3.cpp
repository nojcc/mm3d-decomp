/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_And/z_en_and.c.
 * EnAnd_Init, with EnAnd_ChangeAnim inlined. `this` is `self`. MM3D's: the skeleton comes from the object's archive
 * (0x31B49C to 0x31B51C), the face animations are set up (0x31B538), and unk_CE8 is cleared (0x31B548). */
#include "game/actors/En_And/z_en_and.h"

extern "C" {

#ifdef NON_MATCHING
// 6 words off: the game moves the actor before the play state (0x31B47C), and one register differs.
static s32 EnAnd_ChangeAnim(EnAnd* self, s32 animIndex) {
    s32 didAnimChange = false;

    if (self->animIndex != animIndex) {
        self->animIndex = animIndex;
        didAnimChange = SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnAndAnimationInfo, animIndex);
    }
    return didAnimChange;
}

void EnAnd_Init(Actor* thisx, PlayState* play) {
    EnAnd* self = (EnAnd*)thisx;
    ZARInfo* zarInfo;

    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 14.0f);
    zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_004c3b88(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)-1, self->jointTable, self->morphTable, 20);
    SkelAnime_SetFaceAnimations(&self->faceAnims, &self->skelAnime, 0, 1, -1);
    self->unk_CE8 = false;
    self->animIndex = ENAND_ANIM_NONE;
    EnAnd_ChangeAnim(self, ENAND_ANIM_0);
    Actor_SetScale(&self->actor, 0.01f);
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->flags |= 8;
    self->actionFunc = EnAnd_HandleCutscene;
}
#endif
}
