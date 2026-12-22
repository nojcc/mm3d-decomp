/* armcc 5.04 b82 matched TU. */
/* FUN_003bed80 (0x3BED80), mm's ObjLightswitch_SetupIdle. From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Lightswitch/z_obj_lightswitch.c.
 * As mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. MM3D's sets red, green and blue all to 155 << 6
 * where mm sets 155, 125 and 255. */
#include "game/actors/Obj_Lightswitch/z_obj_lightswitch.h"

extern "C" {

void ObjLightswitch_Idle(ObjLightswitch* self, PlayState* play); // 0x2AB6F4

void FUN_003bed80(ObjLightswitch* self) {
    self->faceState = LIGHTSWITCH_FACE_ASLEEP;
    self->colorR = 155 << 6;
    self->colorG = 155 << 6;
    self->colorB = 155 << 6;
    self->colorAlpha = 255 << 6;
    self->actionFunc = ObjLightswitch_Idle;
}
}
