/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zot/z_en_zot.c.
 * func_80B980FC. `this` is `self`. MM3D's: at the end of the path it plays animation 9 and sets an empty action
 * (0x542860), and after 150 frames the steps have a sound (0x542894 to 0x5428F8). */
#include "game/actors/En_Zot/z_en_zot.h"

extern "C" {

#ifdef NON_MATCHING
// 4 words off: the speed is stored after r0 is set (0x542850).
void func_80B980FC(EnZot* self, PlayState* play) {
    if (self->actor.home.rot.x > 0) {
        self->actor.home.rot.x--;
    } else if (func_80B96E5C(self)) {
        self->actor.speed = 0.0f;
        EnZot_ChangeAnim(self, ENZOT_ANIM_9, ANIMMODE_LOOP);
        self->actionFunc = FUN_005897ec;
    } else {
        self->actor.speed = 8.0f;
        if (self->animIndex != ENZOT_ANIM_3) {
            EnZot_ChangeAnim(self, ENZOT_ANIM_3, ANIMMODE_LOOP);
        }
    }

    if (++self->unk_D86 > 150) {
        if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3.0f) || FUN_004cfac0(&self->skelAnime, 5.0f, 2.0f / 3.0f)) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_ZORA_WALK);
        }
    }
}
#endif
}
