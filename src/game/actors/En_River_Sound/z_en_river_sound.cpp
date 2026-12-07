/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_River_Sound/z_en_river_sound.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_River_Sound/z_en_river_sound.h"

extern "C" {

#ifdef NON_MATCHING
// 23 words off.
void EnRiverSound_Update(Actor* thisx, PlayState* play) {
    EnRiverSound* self = (EnRiverSound*)thisx;
    Vec3f* worldPos = &self->actor.world.pos;
    Vec3f eye;
    s32 bgId;

    Math_Vec3f_Copy(&eye, &play->view.eye);

    if (self->actor.params < RS_RIVER_DEFAULT_LOW_FREQ) {
        // All sfx from river_sound that accesses gAudioEnvironmentalSfx is associated with a closed-loop
        // path that is used to play a regional sfx
        Actor_GetClosestPosOnPath(self->pathPoints, self->numPoints, &eye, worldPos, true);
    } else {
        Actor_GetClosestPosOnPath(self->pathPoints, self->numPoints, &eye, worldPos, false);
        if (BgCheck_EntityRaycastFloor5(&play->colCtx, &self->actor.floorPoly, &bgId, &self->actor, worldPos) !=
            BGCHECK_Y_MIN) {
            self->soundFreqIndex = SurfaceType_GetConveyorSpeed(&play->colCtx, self->actor.floorPoly, bgId);
        } else {
            self->soundFreqIndex = 0;
        }

        if (self->soundFreqIndex == 0) {
            self->soundFreqIndex = self->actor.params - RS_RIVER_DEFAULT_LOW_FREQ;
        } else {
            self->soundFreqIndex--;
        }

        self->soundFreqIndex = CLAMP_MAX(self->soundFreqIndex, 2);
    }
}
#endif
}
