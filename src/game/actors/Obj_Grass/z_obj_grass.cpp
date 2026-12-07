/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Grass/z_obj_grass.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, the actor, which
 * ObjGrass_Init reaches through its Actor parameter thisx (the game keeps that argument register for it) where mm
 * writes this->actor, and MM3D's last line, which sets bit 3 of the actor's unk_020[0] (as ObjSnowball2_Init does).
 * ObjGrassCollider is 0x5C bytes here. */
#include "game/actors/Obj_Grass/z_obj_grass.h"

extern "C" {

void ObjGrass_Init(Actor* thisx, PlayState* play) {
    ObjGrass* self = (ObjGrass*)thisx;
    s32 i;

    Actor_SetScale(thisx, 0.4f);

    for (i = 0; i < ARRAY_COUNT(self->grassElemColliders); i++) {
        Collider_InitCylinder(play, &self->grassElemColliders[i].collider);
        Collider_SetCylinder(play, &self->grassElemColliders[i].collider, thisx, &sObjGrassCylinderInit);
    }

    thisx->colChkInfo.mass = MASS_IMMOVABLE;
    self->unk_3288 = Rand_Next() >> 0x10;
    self->unk_328A = Rand_Next() >> 0x10;
    self->unk_328C = Rand_Next() >> 0x10;
    self->unk_328E = Rand_Next() >> 0x10;
    self->unk_3290 = Rand_Next() >> 0x10;
    thisx->unk_020[0] |= 8;
}
}
