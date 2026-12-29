/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Demo_Syoten/z_demo_syoten.c.
 * func_80C17690. `this` is `self`. MM3D's: the actor's modelMtx is turned to the camera (mm turns its current matrix),
 * and the model at unk_1FC is drawn if there is one (0x4990BC), where mm draws two display lists. mm's test of unk_3E4
 * is gone. */
#include "game/actors/Demo_Syoten/z_demo_syoten.h"

extern "C" {

void func_80C17690(Actor* thisx, PlayState* play) {
    DemoSyoten* self = (DemoSyoten*)thisx;

    Mtx_RotateYSInline(&self->actor.modelMtx, BINANG_ROT180(Camera_GetCamDirYaw(GET_ACTIVE_CAM(play))), MTXMODE_APPLY);

    if (self->unk_1FC != NULL) {
        FUN_001fe898(self->unk_1FC, &self->actor.modelMtx);
        FUN_0020a898(self->unk_1FC, 0);
    }
}
}
