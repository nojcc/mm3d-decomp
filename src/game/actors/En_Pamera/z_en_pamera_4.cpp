/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pamera/z_en_pamera.c.
 * func_80BDA1C8 in its own unit: the other units have statics. The step frames are 0, 4, 8, 12 and 16
 * (mm: 2, 6, 10, 14), checked with FUN_004cfac0(skel, frame, 2/3). The last frame is FUN_0022dc60.
 * func_80BD93CC is inlined. The animation change records animIndex and tail-calls Actor_ChangeAnimationByInfo2.
 * func_80BDA1C8 does not match yet (NON_MATCHING). */
#include "game/actors/En_Pamera/z_en_pamera.h"

extern "C" {

#define NA_SE_EV_PAMERA_WALK 0x10003E1

#ifdef NON_MATCHING
// 15 off, one long. The index 10 is materialised in r1 and copied to r2 for the tail call. The game materialises
// it in r2, which is the argument, and stores animIndex from there.
void func_80BDA1C8(EnPamera* self, PlayState* play) {
    if (self->unk_31E == 1) {
        if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 4.0f, 2.0f / 3) ||
            FUN_004cfac0(&self->skelAnime, 8.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 12.0f, 2.0f / 3) ||
            FUN_004cfac0(&self->skelAnime, 16.0f, 2.0f / 3)) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_PAMERA_WALK);
        }
        if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
            self->unk_31E = 0;
            self->unk_310 = 0;
            self->unk_314 = 0;
            self->animIndex = PAMELA_ANIM_10;
            Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnPameraAnimationInfo, PAMELA_ANIM_10);
        }
    }
}
#endif
}
