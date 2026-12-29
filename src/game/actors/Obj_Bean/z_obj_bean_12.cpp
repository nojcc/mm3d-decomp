/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Bean/z_obj_bean.c.
 * func_80938E00. `this` is `self`. MM3D's: three models are drawn at the actor's modelMtx, where mm draws display
 * lists. */
#include "game/actors/Obj_Bean/z_obj_bean.h"

extern "C" {

#ifdef NON_MATCHING
// 29 words off: the game keeps the address of the matrix in another register.
void func_80938E00(Actor* thisx, PlayState* play) {
    ObjBean* self = (ObjBean*)thisx;

    if (self->unk_1FE & 4) {
        FUN_001fe898(self->unk_2C4, &self->dyna.actor.modelMtx);
        FUN_0020a898(self->unk_2C4, 0);
    }

    if (self->unk_1FE & 2) {
        FUN_001fe898(self->unk_2C8, &self->dyna.actor.modelMtx);
        FUN_0020a898(self->unk_2C8, 0);
    }

    if (self->unk_1FE & 1) {
        FUN_001f0738(&self->dyna.actor.modelMtx, self->dyna.actor.world.pos, &self->dyna.actor.shape.rot);
        Mtx_Scale(&self->dyna.actor.modelMtx, self->unk_274, self->unk_274, self->unk_274);
        FUN_001fe898(self->unk_2CC, &self->dyna.actor.modelMtx);
        FUN_0020a898(self->unk_2CC, 1);
    }
}
#endif
}
