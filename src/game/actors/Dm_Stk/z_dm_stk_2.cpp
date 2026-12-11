/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Dm_Stk/z_dm_stk.c.
 * DmStk_WaitForTelescope in its own unit so it does not reschedule the matched functions in z_dm_stk.cpp.
 * The on-screen test is x in [110, 290) and y in [30, 210) (mm: 70 and 30 inside a 320x240 screen). */
#include "game/actors/Dm_Stk/z_dm_stk.h"

extern "C" {

void DmStk_WaitForTelescope(DmStk* self, PlayState* play) {
    Vec3f screenPos;

    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_74_20)) {
        Play_GetScreenPos(play, &self->actor.world.pos, &screenPos);
        if (play->view.fovy < 25.0f) {
            if ((screenPos.x >= 110.0f) && (screenPos.x < (SCREEN_WIDTH - 110.0f)) && (screenPos.y >= 30.0f) &&
                (screenPos.y < (SCREEN_HEIGHT - 30.0f))) {
                Environment_StopTime();
                self->actionFunc = DmStk_StartTelescopeCutscene;
            }
        }
    }
}
}
