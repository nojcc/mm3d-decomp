/* NON_MATCHING: see func_80BDA0FC. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pamera/z_en_pamera.c.
 * func_80BDA0FC. Its own unit: the other units have statics. On the last frame, checked with
 * FUN_0022dc60(skel, endFrame, 2/3), func_80BD93CC is inlined and the animation change records
 * animIndex and tail-calls Actor_ChangeAnimationByInfo2. */
#include "game/actors/En_Pamera/z_en_pamera.h"

extern "C" {

#define PAMELA_ANIM_6 6

#ifdef NON_MATCHING
// 9 off, one long. The index 6 is materialised in r1 and copied to r2 for the tail call. The game
// materialises it in r2, which is the argument, and stores animIndex from there.
void func_80BDA0FC(EnPamera* self, PlayState* play) {
    if (self->unk_31E == 1) {
        if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
            self->unk_31E = 0;
            self->unk_310 = 0;
            self->unk_314 = 0;
            self->animIndex = PAMELA_ANIM_6;
            Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnPameraAnimationInfo, PAMELA_ANIM_6);
        }
    }
}
#endif
}
