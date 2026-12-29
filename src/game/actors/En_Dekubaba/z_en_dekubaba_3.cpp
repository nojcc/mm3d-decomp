/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dekubaba/z_en_dekubaba.c.
 * EnDekubaba_SetupWait. `this` is `self`. MM3D's: the timer is 68 (mm's 45) and the spheres' height is pos.y - 7.0f, a
 * float (mm: (s32)pos.y - 7).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Dekubaba/z_en_dekubaba.h"

extern "C" {

#ifdef NON_MATCHING
// About 56 words off: the order of the stores and the registers.
void EnDekubaba_SetupWait(EnDekubaba* self) {
    s32 i;
    ColliderJntSphElement* jntSphElem;

    self->actor.shape.rot.x = -0x4000;
    self->stemSectionAngle[0] = self->stemSectionAngle[1] = self->stemSectionAngle[2] = self->actor.shape.rot.x;

    CopyF32(&self->actor.world.pos.x, &self->actor.home.pos.x);
    CopyF32(&self->actor.world.pos.z, &self->actor.home.pos.z);
    self->actor.world.pos.y = self->actor.home.pos.y + 14.0f * self->size;

    Actor_SetScale(&self->actor, self->size * 0.01f * 0.5f);

    self->collider.base.colMaterial = COL_MATERIAL_HARD;
    self->collider.base.acFlags |= AC_HARD;
    self->timer = 68;

    for (i = 1; i < 7; i++) {
        jntSphElem = &self->collider.elements[i];
        CopyF32(&jntSphElem->dim.worldSphere.center.x, &self->actor.world.pos.x);
        jntSphElem->dim.worldSphere.center.y = self->actor.world.pos.y - 7.0f;
        CopyF32(&jntSphElem->dim.worldSphere.center.z, &self->actor.world.pos.z);
    }

    self->actionFunc = EnDekubaba_Wait;
}
#endif
}
