/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Hamishi/z_obj_hamishi.c.
 * ObjHamishi_Draw (0x487838). `this` is `self` in C++ as in zeldaret/oot3d. MM3D's draws the model in both branches
 * where mm builds display lists: the opaque one clears bit 4 of the material's flags and gives constant colour 4 an
 * alpha of 1 (0x48787C to 0x4878D0); the fading one sets the bit and takes the alpha from shadowAlpha / 255
 * (0x48790C to 0x487970). */
#include "game/actors/Obj_Hamishi/z_obj_hamishi.h"

extern "C" {

void ObjHamishi_Draw(Actor* thisx, PlayState* play) {
    ObjHamishi* self = (ObjHamishi*)thisx;

    if ((thisx->projectedPos.z <= 2150.0f) || ((self->unk_266 & 1) && (thisx->projectedPos.z < 2250.0f))) {
        thisx->shape.shadowAlpha = 160;

        FUN_001b6538(FUN_001f26c8(self->model), 4);
        FUN_005e7cdc(FUN_001f26c8(self->model), 4, 0.0f, 0.0f, 0.0f, 1.0f);
        FUN_001fe898(self->model, &thisx->modelMtx);
        FUN_0020a898(self->model, 0);
    } else if (thisx->projectedPos.z < 2250.0f) {
        f32 sp20 = (2250.0f - thisx->projectedPos.z) * 2.55f;

        thisx->shape.shadowAlpha = sp20 * 0.627451f;

        FUN_001e4d54(FUN_001f26c8(self->model), 4);
        FUN_005e7cdc(FUN_001f26c8(self->model), 4, 0.0f, 0.0f, 0.0f, thisx->shape.shadowAlpha / 255.0f);
        FUN_001fe898(self->model, &thisx->modelMtx);
        FUN_0020a898(self->model, 0);
    } else {
        thisx->shape.shadowAlpha = 0;
    }
}
}
