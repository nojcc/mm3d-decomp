/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zot/z_en_zot.c.
 * func_80B96E5C in its own unit: z_en_zot.cpp calls it, so defining it there would inline it.
 * MM3D's: the range is speed squared times 2/3 times 5, mm's speed squared times 9. */
#include "game/actors/En_Zot/z_en_zot.h"

extern "C" {

#ifdef NON_MATCHING
// 7 off, same size. One is the Lib_SegmentedToVirtual call, a nop once linked. The min step is materialised
// in r2, the game uses r3. The speed square stays in s0 and 2/3 in s2; the game keeps the square in s2 and 2/3 in s0.
// The range is two statements so 2/3 and 5 stay separate pool constants; one expression folds them to 10/3.
s32 func_80B96E5C(EnZot* self) {
    Path* path = self->path;
    Vec3s* points;
    f32 diffX;
    f32 diffZ;
    f32 range;

    if (path == NULL) {
        return true;
    }

    points = &((Vec3s*)Lib_SegmentedToVirtual(path->points))[self->unk_D80];
    diffX = points->x - self->actor.world.pos.x;
    diffZ = points->z - self->actor.world.pos.z;
    self->actor.world.rot.y = Math_Atan2S(diffX, diffZ);
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.world.rot.y, 2, 0x7D0, 0xC8);
    range = SQ(self->actor.speed) * (2.0f / 3.0f);
    range *= 5.0f;

    if (self->unk_D80 == 0) {
        range = SQ(20.0f);
    }

    if ((SQ(diffX) + SQ(diffZ)) < range) {
        self->unk_D80++;
        if (self->unk_D80 >= path->count) {
            self->actor.world.pos.x = points->x;
            self->actor.world.pos.z = points->z;
            return true;
        }
    }

    return false;
}
#endif
}
