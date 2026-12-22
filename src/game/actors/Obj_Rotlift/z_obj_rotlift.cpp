/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Rotlift/z_obj_rotlift.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d;
 * ObjRotlift_MoveDekuFlowers is static because MM3D inlines it. MM3D turns 133 a frame where mm's turns 200
 * (20 fps to 30 fps), and plays the lift's sound from Update. */
#include "game/actors/Obj_Rotlift/z_obj_rotlift.h"

extern "C" {

#ifdef NON_MATCHING
// 1 word off: the game loads shape.rot.y with ldrsh where this has ldrh. MM3D tests params < 0 first (mm tests
// params >= 0), which sets the two speeds in the game's order.
static void ObjRotlift_MoveDekuFlowers(ObjRotlift* self) {
    DynaPolyActor** dekuFlower = self->dekuFlowers;
    DynaPolyActor* curDekuFlower;
    f32 posOffset = 300.0f;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(self->dekuFlowers); i++, dekuFlower++) {
        curDekuFlower = *dekuFlower;

        if (curDekuFlower->actor.update == NULL) {
            *dekuFlower = NULL;
        } else {
            curDekuFlower->actor.world.pos.x =
                self->dyna.actor.world.pos.x + posOffset * Math_SinS(self->dyna.actor.shape.rot.y);
            curDekuFlower->actor.world.pos.y = self->dyna.actor.world.pos.y + 380.0f * self->dyna.actor.scale.y;
            curDekuFlower->actor.world.pos.z =
                self->dyna.actor.world.pos.z + posOffset * Math_CosS(self->dyna.actor.shape.rot.y);
            curDekuFlower->actor.shape.rot.y = self->dyna.actor.shape.rot.y;
        }

        posOffset -= 600.0f;
    }
}

void ObjRotlift_Update(Actor* thisx, PlayState* play) {
    ObjRotlift* self = (ObjRotlift*)thisx;
    s16 angShift;
    s32 angVelocity;

    if (OBJROTLIFT_GET_TYPE(&self->dyna.actor) == OBJROTLIFT_TYPE_PLATFORMS) {
        ObjRotlift_MoveDekuFlowers(self);
    }

    if (self->dyna.actor.params < 0) {
        angVelocity = 133;
    } else {
        angVelocity = -133;
    }

    angShift = angVelocity;
    thisx->shape.rot.y += angShift;
    Audio_PlaySfx_AtPos(&self->dyna.actor.world.pos, 0x1000400);
}
#endif

// 0x4889E8, mm's ObjRotlift_Draw by the draw slot of the actor's profile (0x68BC28): draws the model with a
// copy of the actor's matrix.
void FUN_004889e8(Actor* thisx, PlayState* play) {
    ObjRotlift* self = (ObjRotlift*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
