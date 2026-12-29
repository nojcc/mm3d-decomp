/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kusa2/z_en_kusa2.c.
 * func_80A5E9B4. MM3D's, for which `self` is added: the matrix is a copy of the actor's (0x4F9DF8), and the model is
 * drawn with it, if there is one, after FUN_001b6538 and FUN_001b6518 on the actor's ModelMaterial. */
#include "game/actors/En_Kusa2/z_en_kusa2.h"

extern "C" {

void func_80A5E9B4(Actor* thisx, PlayState* play) {
    EnKusa2* self = (EnKusa2*)thisx;
    Mtx34 mtx(thisx->modelMtx);
    Vec3s sp18;

    sp18.x = thisx->shape.rot.x + D_80A5EAFC.x;
    sp18.y = thisx->shape.rot.y + D_80A5EAFC.y;
    sp18.z = thisx->shape.rot.z + D_80A5EAFC.z;
    FUN_001f0738(&mtx, thisx->world.pos, &sp18);
    Mtx_Scale(&mtx, thisx->scale.x, thisx->scale.y, thisx->scale.z);

    if (self->model != NULL) {
        FUN_001b6538((ModelMaterial*)thisx->unk_17C, 4);
        FUN_001b6518((ModelMaterial*)thisx->unk_17C, 0);
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
