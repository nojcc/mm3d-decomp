/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Egol/z_en_egol.c.
 * EnEgol_SetupWalk, with EnEgol_GetWaypoint inlined. Function bodies as mm's but for `this`, which is
 * `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Egol/z_en_egol.h"

extern "C" {

static void EnEgol_SetupWalk_GetWaypoint(EnEgol* self) {
    if ((self->pathIndex != PATH_INDEX_NONE) && (self->path != NULL) &&
        !SubS_CopyPointFromPath(self->path, self->waypoint, &self->waypointPos)) {
        Actor_Kill(&self->actor);
    }
}

void EnEgol_SetupWalk(EnEgol* self) {
    EnEgol_ChangeAnim(self, EYEGORE_ANIM_WALK);
    self->laserCount = 0;
    EnEgol_SetupWalk_GetWaypoint(self);
    self->action = EYEGORE_ACTION_WALK;
    self->actionFunc = EnEgol_Walk;
}
}
