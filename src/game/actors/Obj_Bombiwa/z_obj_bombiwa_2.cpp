/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Bombiwa/z_obj_bombiwa.c.
 * func_8093A418, the small boulder's draw. `this` is `self`. MM3D draws its model with the actor's matrix and fades it
 * through the material, where mm draws display lists. */
#include "game/actors/Obj_Bombiwa/z_obj_bombiwa.h"

extern "C" {

#ifdef NON_MATCHING
// About 26 words off: the registers and the order of the constants.
void func_8093A418(Actor* thisx, PlayState* play) {
    ObjBombiwa* self = (ObjBombiwa*)thisx;
    Mtx34 mtx(self->actor.modelMtx);
    f32 sp28;

    if ((self->actor.projectedPos.z <= 2200.0f) || ((self->unk_203 & 1) && (self->actor.projectedPos.z < 2300.0f))) {
        self->actor.shape.shadowAlpha = 160;
        FUN_001b6518((ModelMaterial*)self->actor.unk_17C, 0);
        if (self->model != NULL) {
            FUN_001fe898(self->model, &mtx);
            FUN_0020a898(self->model, 0);
        }
        return;
    }

    if (self->actor.projectedPos.z < 2300.0f) {
        sp28 = (2300.0f - self->actor.projectedPos.z) * 2.55f;

        self->actor.shape.shadowAlpha = sp28 * (160.0f / 255.0f);
        if (sp28 < 255.0f) {
            FUN_001e4d54((ModelMaterial*)self->actor.unk_17C, 4);
            FUN_001b6518((ModelMaterial*)self->actor.unk_17C, 1);
            FUN_005e7cdc((ModelMaterial*)self->actor.unk_17C, 4, 1.0f, 1.0f, 1.0f, sp28 * (1.0f / 255.0f));
        } else {
            FUN_001b6518((ModelMaterial*)self->actor.unk_17C, 0);
        }
        if (self->model != NULL) {
            FUN_001fe898(self->model, &mtx);
            FUN_0020a898(self->model, 0);
        }
    } else {
        self->actor.shape.shadowAlpha = 0;
    }
}
#endif
}
