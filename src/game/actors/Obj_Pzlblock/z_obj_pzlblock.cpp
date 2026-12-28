/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Pzlblock/z_obj_pzlblock.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. CopyF32 copies a float where the game's bytes copy it through a core
 * register (CONTRIBUTING section 6). D_809A4060's entries hold MM3D's collision header and model indices in place of
 * mm's pointers. func_809A3A48 clears unk_16E with one memset where mm zeroes [1], [2], [3] and [0] in turn.
 * ObjPzlblock_Update: MM3D also makes the block's model (func_003B9C2C, kept in self->model), takes the collision
 * header from the actor's object through FUN_00334434. It reaches the actor through thisx throughout, where mm writes
 * this->dyna.actor.
 * FUN_00466ff0 is mm's ObjPzlblock_Destroy by the destroy slot of the actor's profile (0x68BB80); MM3D's also frees
 * the model. */
#include "game/actors/Obj_Pzlblock/z_obj_pzlblock.h"

extern "C" {

ObjPzlblockStruct D_809A4060[] = {
    { GAMEPLAY_DANGEON_KEEP, 2, 19 },
    { OBJECT_SECOM_OBJ, 1, 3 },
};

void func_809A3A48(ObjPzlblock* self) {
    self->actionFunc = func_809A3A74;
    memset(self->unk_16E, 0, sizeof(self->unk_16E));
    self->updBgCheckInfoFlags = UPDBGCHECKINFO_FLAG_4;
}

void ObjPzlblock_Update(Actor* thisx, PlayState* play) {
    s32 pad;
    ObjPzlblock* self = (ObjPzlblock*)thisx;

    CopyF32(&thisx->world.pos.y, &thisx->home.pos.y);
    Actor_UpdateBgCheckInfo(play, thisx, 15.0f, 30.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);

    if (Object_IsLoaded(&play->objectCtx, self->objectSlot)) {
        ObjPzlblockStruct* sp2C = &D_809A4060[OBJPZLBLOCK_GET_1000(thisx)];

        thisx->objectSlot = self->objectSlot;
        Actor_SetObjectDependency(play, thisx);
        self->model = func_003B9C2C(thisx, play, sp2C->modelIndex, 1);
        DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(thisx, play, sp2C->colHeaderIndex));
        thisx->update = func_809A3E58;
        thisx->draw = func_809A3F0C;
    }
}

// Draws the model with a copy of the actor's matrix, where mm draws a display list.
void func_809A3F0C(Actor* thisx, PlayState* play) {
    ObjPzlblock* self = (ObjPzlblock*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

void FUN_00466ff0(Actor* thisx, PlayState* play) {
    ObjPzlblock* self = (ObjPzlblock*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    func_0048E654(&self->model);
}
}
