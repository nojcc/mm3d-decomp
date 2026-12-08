/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kendo_Js/z_en_kendo_js.c:
 * EnKendoJs_SetupMessageStateHandler and EnKendoJs_SpawnLog, which MM3D calls out of line but armcc inlines in a unit
 * with EnKendoJs_AwaitTalk or EnKendoJs_ExpertCourse. Function bodies as mm's but for `this`, which is `self` in C++
 * as in zeldaret/oot3d, and MM3D's in EnKendoJs_SetupMessageStateHandler: it takes the play state (mm's takes the
 * actor alone) and first calls FUN_0061c1bc(play->cameraPtrs[CAM_ID_MAIN], false), which mm does not have.
 */
#include "game/actors/En_Kendo_Js/z_en_kendo_js.h"

extern "C" {

void EnKendoJs_SetupMessageStateHandler(EnKendoJs* self, PlayState* play) {
    FUN_0061c1bc(play->cameraPtrs[CAM_ID_MAIN], false);
    self->actionFunc = EnKendoJs_HandleMessageState;
}

void EnKendoJs_SpawnLog(EnKendoJs* self, PlayState* play, s32 position) {
    f32 x = self->pathPoints[position].x;
    f32 y = self->pathPoints[position].y;
    f32 z = self->pathPoints[position].z;

    Actor_SpawnAsChild(&play->actorCtx, &self->actor, play, ACTOR_EN_MARUTA, x, y, z, 0, 0, 0, 0);
    self->numLogs++;
}
}
