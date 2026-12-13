/* NON_MATCHING: see func_80BD8D1C. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pamera/z_en_pamera.c.
 * func_80BD8D1C. Its own file, so the other units' statics stay inlined.
 * MM3D's: the hide timer is 300. The animation change records animIndex and calls
 * Actor_ChangeAnimationByInfo2. func_80BD8D80 is inlined: the waypoint steps back, the action
 * becomes func_80BD8DB0 and gravity is stored after it. */
#include "game/actors/En_Pamera/z_en_pamera.h"

extern "C" {

#ifdef NON_MATCHING
// 11 off, one long. The timer, the speed, the waypoint and the inlined setup match. The animation
// index is materialised in r0 and copied to r2, where the game materialises it in r2.
static void EnPamera_ChangeAnim(EnPamera* self, s32 animIndex) {
    self->animIndex = animIndex;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnPameraAnimationInfo, animIndex);
}

void func_80BD8D1C(EnPamera* self, PlayState* play) {
    if (self->hideInisdeTimer++ > 300) {
        self->actor.speed = 1.5f;
        EnPamera_ChangeAnim(self, PAMELA_ANIM_1);
        if (self->waypointIndex > 0) {
            self->waypointIndex--;
        }
        self->actor.gravity = -2.0f;
        self->actionFunc = func_80BD8DB0;
    }
}
#endif
}
