/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dekubaba/z_en_dekubaba.c: the
 * functions MM3D calls out of line from z_en_dekubaba.cpp rather than inlining them, so a second unit. */
#include "game/actors/En_Dekubaba/z_en_dekubaba.h"

extern "C" {

void EnDekubaba_UpdateHeadPosition(EnDekubaba* self) {
    f32 horizontalHeadShift = (Math_CosS(self->stemSectionAngle[0]) + Math_CosS(self->stemSectionAngle[1]) +
                               Math_CosS(self->stemSectionAngle[2])) *
                              20.0f;

    self->actor.world.pos.x =
        self->actor.home.pos.x + Math_SinS(self->actor.shape.rot.y) * (horizontalHeadShift * self->size);
    self->actor.world.pos.y =
        self->actor.home.pos.y - (Math_SinS(self->stemSectionAngle[0]) + Math_SinS(self->stemSectionAngle[1]) +
                                  Math_SinS(self->stemSectionAngle[2])) *
                                     20.0f * self->size;
    self->actor.world.pos.z =
        self->actor.home.pos.z + Math_CosS(self->actor.shape.rot.y) * (horizontalHeadShift * self->size);
}
}
