/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Numa_Hana/z_bg_numa_hana.c.
 * BgNumaHana_Destroy. `this` is `self`. MM3D also frees its models, two of them six at a time (from 0x44E028). */
#include "game/actors/Bg_Numa_Hana/z_bg_numa_hana.h"

extern "C" {

void BgNumaHana_Destroy(Actor* thisx, PlayState* play) {
    BgNumaHana* self = (BgNumaHana*)thisx;
    s32 i;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    if (BG_NUMA_HANA_GET_TYPE(&self->dyna.actor) == BG_NUMA_HANA_TYPE_NORMAL) {
        FireObj_Destroy(play, &self->fire);
        Collider_DestroyCylinder(play, &self->torchCollider);
    }

    func_0048E654(&self->unk_420);
    for (i = 0; i < ARRAY_COUNT(self->unk_424); i++) {
        func_0048E654(&self->unk_424[i]);
        func_0048E654(&self->unk_43C[i]);
    }
    FUN_00208e4c(&self->unk_454);
}
}
