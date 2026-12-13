/* armcc 5.04 b82. NON_MATCHING: see EnPp_PointlessPosCheck. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pp/z_en_pp.c.
 * EnPp_PointlessPosCheck, in its own unit so the statics in the other units stay inlined.
 * `this` is `self`. */
#include "game/actors/En_Pp/z_en_pp.h"

extern "C" {

#ifdef NON_MATCHING
// 20 off, same length. The closing distance is a square root compared with 2, where the game compares the
// sum of squares with 4 and predicates the two stores. Writing the compare as the square was one word longer.
s32 EnPp_PointlessPosCheck(EnPp* self) {
    f32 diffX = self->actor.home.pos.x - self->actor.world.pos.x;
    f32 diffZ = self->actor.home.pos.z - self->actor.world.pos.z;
    f32 radius;
    s16 angle;
    Vec3f nearDuplicateWorldPos;

    radius = sqrtf(SQ(diffX) + SQ(diffZ));
    angle = Math_Vec3f_Yaw(&self->actor.home.pos, &self->actor.world.pos);
    Math_Vec3f_Copy(&nearDuplicateWorldPos, &self->actor.home.pos);
    nearDuplicateWorldPos.x += Math_SinS(angle) * radius;
    nearDuplicateWorldPos.z += Math_CosS(angle) * radius;
    Math_ApproachF(&self->actor.world.pos.x, nearDuplicateWorldPos.x, 0.3f, 2.0f);
    Math_ApproachF(&self->actor.world.pos.z, nearDuplicateWorldPos.z, 0.3f, 2.0f);
    diffX = self->actor.world.pos.x - nearDuplicateWorldPos.x;
    diffZ = self->actor.world.pos.z - nearDuplicateWorldPos.z;
    if (sqrtf(SQ(diffX) + SQ(diffZ)) < 2.0f) {
        self->actor.world.pos.x = nearDuplicateWorldPos.x;
        self->actor.world.pos.z = nearDuplicateWorldPos.z;
        return true;
    }
    return false;
}
#endif
}
