/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Dm_Stk/z_dm_stk.c. Function body as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and MM3D's frame 30 where mm's is 20. */
#include "game/actors/Dm_Stk/z_dm_stk.h"

extern "C" {

void DmStk_ClockTower_WaitForDropOcarinaCutsceneToEnd(DmStk* self, PlayState* play) {
    if ((play->csCtx.state != CS_STATE_IDLE) && (play->csCtx.curFrame > 30)) {
        self->actionFunc = DmStk_ClockTower_Idle;
    }
}
}
