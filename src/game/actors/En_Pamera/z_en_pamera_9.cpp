/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pamera/z_en_pamera.c.
 * func_80BD9F3C is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Pamera/z_en_pamera.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: the frames are tested at 2/3 speed, the last one as the animation's end (mm: 25; 0x42F094). 60 words off: the
// game keeps the animation's address in a register (0x42F010), which moves what follows.
static void EnPamera_ChangeAnim(EnPamera* self, s32 animIndex) {
    self->animIndex = animIndex;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnPameraAnimationInfo, animIndex);
}

static void func_80BD93CC(EnPamera* self, s16 arg1, s16 arg2) {
    self->unk_310 = arg1;
    self->unk_314 = arg2;
}

void func_80BD9F3C(EnPamera* self, PlayState* play) {
    if (self->unk_31E == 1) {
        if (FUN_004cfac0(&self->skelAnime, 2.0f, 2.0f / 3.0f) || FUN_004cfac0(&self->skelAnime, 6.0f, 2.0f / 3.0f) ||
            FUN_004cfac0(&self->skelAnime, 10.0f, 2.0f / 3.0f) || FUN_004cfac0(&self->skelAnime, 14.0f, 2.0f / 3.0f) ||
            FUN_004cfac0(&self->skelAnime, 18.0f, 2.0f / 3.0f) || FUN_004cfac0(&self->skelAnime, 22.0f, 2.0f / 3.0f) ||
            FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_PAMERA_WALK);
        }
        if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
            self->unk_31E = 0;
            func_80BD93CC(self, 0, 0);
            EnPamera_ChangeAnim(self, PAMELA_ANIM_6);
        }
    }
}
#endif
}
