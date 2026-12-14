/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Railgibud/z_en_railgibud.c.
 * EnRailgibud_Cutscene_Update in its own unit. MM3D calls Actor_MoveWithGravity where mm calls
 * EnRailgibud_PerformCutsceneActions, and updates the skeleton with FUN_004cfab0. `this` is `self`. */
#include "game/actors/En_Railgibud/z_en_railgibud.h"

extern "C" {

void EnRailgibud_Cutscene_Update(Actor* thisx, PlayState* play) {
    EnRailgibud* self = (EnRailgibud*)thisx;

    self->actionFunc(self, play);
    Actor_MoveWithGravity(&self->actor);
    FUN_004cfab0(&self->skelAnime);
}
}
