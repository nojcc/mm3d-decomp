/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pamera/z_en_pamera.c.
 * func_80BD8A7C in its own unit: the other two units have statics. MM3D inlines func_80BD92D0 and
 * func_80BD8700. The animation change records animIndex and calls Actor_ChangeAnimationByInfo2.
 * func_80BD8A7C does not match yet (NON_MATCHING). */
#include "game/actors/En_Pamera/z_en_pamera.h"

extern "C" {

#ifdef NON_MATCHING
// 16 off, the same length. play is saved in r7 and the zero in r6 (the game: play in r6, zero in r7).
// pathIndex > -1 is cmn/ble (the game: cmp #0/blt). Lib_SegmentedToVirtual is still a call here.
static void func_80BD8700(EnPamera* self) {
    self->hideInisdeTimer = 0;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->animIndex = PAMELA_ANIM_0;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnPameraAnimationInfo, PAMELA_ANIM_0);
    self->actionFunc = func_80BD8758;
}

static void func_80BD92D0(EnPamera* self, PlayState* play) {
    s32 pathIndex = self->additionalPathIndex;
    Path* path = &play->setupPathList[pathIndex];

    if (pathIndex > PATH_INDEX_NONE) {
        self->pathPoints = (Vec3s*)Lib_SegmentedToVirtual(path->points);
        self->waypointIndex = 0;
        self->pathCount = path->count;
        self->additionalPathIndex = path->additionalPathIndex;
    }
}

void func_80BD8A7C(EnPamera* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, Math_Vec3f_Yaw(&self->actor.world.pos, &self->actor.home.pos), 0xA,
                       0x3000, 0x100);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    if (Math_Vec3f_StepTo(&self->actor.world.pos, &self->actor.home.pos, 1.5f) < 10.0f) {
        CLEAR_WEEKEVENTREG(WEEKEVENTREG_59_01);
        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_61_04)) {
            func_80BD92D0(self, play);
            SET_WEEKEVENTREG(WEEKEVENTREG_61_04);
        }
        func_80BD8700(self);
    }
}
#endif
}
