/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pamera/z_en_pamera.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: mm's
 * Actor_ChangeAnimationByInfo call goes through EnPamera_ChangeAnim, a helper MM3D adds (the name is ours), which
 * also records the animation in animIndex and calls Actor_ChangeAnimationByInfo2, and func_80BD8B50 sets the
 * gravity before the action function (mm: after). func_80BD8B50 is static: MM3D inlines it. MM3D inlines
 * EnPamera_ChangeAnim too, but func_80BD8964 matches only with it external, and armlink removed it
 * (symbols/removed.csv). */
#include "game/actors/En_Pamera/z_en_pamera.h"

extern "C" {

static void func_80BD8B50(EnPamera* self) {
    self->actor.gravity = -2.0f;
    self->actionFunc = func_80BD8B70;
}

void EnPamera_ChangeAnim(EnPamera* self, s32 animIndex) {
    self->animIndex = animIndex;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnPameraAnimationInfo, animIndex);
}

void func_80BD8964(EnPamera* self, PlayState* play) {
    Vec3f vec;

    vec.x = self->pathPoints->x;
    vec.y = self->pathPoints->y;
    vec.z = self->pathPoints->z;

    if (Math_Vec3f_StepTo(&self->actor.world.pos, &vec, 1.0f) < 5.0f) {
        self->actor.speed = 1.5f;
        EnPamera_ChangeAnim(self, PAMELA_ANIM_1);
        SET_WEEKEVENTREG(WEEKEVENTREG_59_01);
        func_80BD8B50(self);
    }
}
}
