/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Dora/z_obj_dora.c.
 * ObjDora_MoveGong and ObjDora_Wait, as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * ObjDora_SetupWait is static because MM3D inlines it (0x2B9CE4). */
#include "game/actors/Obj_Dora/z_obj_dora.h"

extern "C" {

static void ObjDora_SetupWait(ObjDora* self) {
    self->actionFunc = ObjDora_Wait;
}

void ObjDora_MoveGong(ObjDora* self, PlayState* play) {
    if ((self->gongForce.y < 182.0f) && (self->gongForce.z < 182.0f)) {
        self->lastGongHitType = DORA_HIT_LIGHT;
        ObjDora_SetupWait(self);
    }

    Math_SmoothStepToF(&self->gongForce.x, 0, 0.2f, 0.2f, 0.1f);
    Math_SmoothStepToF(&self->gongForce.y, 0, 0.5f, 54.0f, 18.0f);
    Math_SmoothStepToF(&self->gongForce.z, 0, 0.5f, 54.0f, 18.0f);
    self->gongAngle.x += 0x1555;
    self->gongAngle.z += 0x238E;
    self->gongRotation.x = Math_SinS(self->gongAngle.x) * self->gongForce.y;
    self->gongRotation.z = Math_SinS(self->gongAngle.z) * self->gongForce.z;
}

void ObjDora_Wait(ObjDora* self, PlayState* play) {
}
}
