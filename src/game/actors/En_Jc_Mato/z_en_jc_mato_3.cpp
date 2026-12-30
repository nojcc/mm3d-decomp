/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Jc_Mato/z_en_jc_mato.c.
 * EnJcMato_Draw, in its own unit; its static's guard is at 0x67ABB4, before z_en_jc_mato.cpp's data. `this` is `self`,
 * and mm's static vector is built on first use, so it is Vec3fCtor (0x45A354 to 0x45A390). MM3D's: a copy of the
 * actor's matrix stands for mm's current one (0x45A39C). Where mm draws its display list, the actor's model gets that
 * matrix and is drawn, if there is one (0x45A3A0 to 0x45A3BC). FUN_00224540 is Matrix_MultVec3f on the copy. */
#include "game/actors/En_Jc_Mato/z_en_jc_mato.h"

extern "C" {

void EnJcMato_Draw(Actor* thisx, PlayState* play) {
    static Vec3fCtor sOffset(0.0f, -2500.0f, 0.0f);
    EnJcMato* self = (EnJcMato*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }

    FUN_00224540(&self->pos, &mtx, &sOffset);
}
}
