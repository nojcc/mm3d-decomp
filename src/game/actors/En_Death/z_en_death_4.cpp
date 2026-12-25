/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Death/z_en_death.c: EnDeath_UpdateSpinAttackTris, in its own unit so that its callers in
 * the other files do not inline it. The three points are an array, which gives the game's order on the stack (mm's are
 * three vectors), and each x and z is one expression (mm: a copy, then `+=`).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Death/z_en_death.h"

extern "C" {

void EnDeath_UpdateSpinAttackTris(EnDeath* self) {
    f32 sinRotY = Math_SinS(self->actor.shape.rot.y);
    f32 cosRotY = Math_CosS(self->actor.shape.rot.y);
    Vec3f p[3];

    p[0].x = self->actor.world.pos.x - 70.0f * cosRotY + 75.0f * sinRotY;
    p[0].y = self->actor.world.pos.y + -10.0f;
    p[0].z = self->actor.world.pos.z + 70.0f * sinRotY + 75.0f * cosRotY;

    p[1].x = self->actor.world.pos.x + 70.0f * cosRotY + 65.0f * sinRotY;
    p[1].y = p[0].y + 150.0f;
    p[1].z = self->actor.world.pos.z - 70.0f * sinRotY + 65.0f * cosRotY;

    p[2].x = p[0].x + -10.0f * sinRotY;
    p[2].y = p[1].y;
    p[2].z = p[0].z + -10.0f * cosRotY;
    Collider_SetTrisVertices(&self->weaponSpinningCollider, 0, &p[0], &p[1], &p[2]);

    p[2].x = p[1].x + 10.0f * sinRotY;
    CopyF32(&p[2].y, &p[0].y);
    p[2].z = p[1].z + 10.0f * cosRotY;
    Collider_SetTrisVertices(&self->weaponSpinningCollider, 1, &p[0], &p[2], &p[1]);
}
}
