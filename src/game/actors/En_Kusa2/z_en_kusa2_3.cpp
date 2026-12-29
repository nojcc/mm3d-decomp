/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kusa2/z_en_kusa2.c.
 * func_80A5EA48, with func_80A5E80C inlined. `this` is `self`. MM3D's: the model at the actor's modelMtx is drawn, if
 * there is one, where mm draws display lists,
 * and the fading one's alpha is set in constant colour 4 of the actor's ModelMaterial (unk_17C). At 0xFF, FUN_001b6538
 * and FUN_001b6518 set the material up before the draw (0x4F55DC, 0x4F55E8). */
#include "game/actors/En_Kusa2/z_en_kusa2.h"

extern "C" {

static void func_80A5E80C(EnKusa2* self, s32 arg1) {
    if (self->model != NULL) {
        FUN_001e4d54((ModelMaterial*)self->actor.unk_17C, 4);
        FUN_005e7cdc((ModelMaterial*)self->actor.unk_17C, 4, 0.0f, 0.0f, 0.0f, arg1 / 255.0f);
        FUN_001fe898(self->model, &self->actor.modelMtx);
        FUN_0020a898(self->model, 0);
    }
}

void func_80A5EA48(Actor* thisx, PlayState* play) {
    EnKusa2* self = (EnKusa2*)thisx;

    if (self->unk_28F == 0xFF) {
        if (self->model != NULL) {
            FUN_001b6538((ModelMaterial*)self->actor.unk_17C, 4);
            FUN_001b6518((ModelMaterial*)self->actor.unk_17C, 0);
            FUN_001fe898(self->model, &self->actor.modelMtx);
            FUN_0020a898(self->model, 0);
        }
    } else {
        func_80A5E80C(self, self->unk_28F);
    }
}
}
