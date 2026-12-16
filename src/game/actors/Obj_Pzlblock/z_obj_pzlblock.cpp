/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Pzlblock/z_obj_pzlblock.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. CopyF32 copies a float where the game's bytes copy it through a core
 * register (CONTRIBUTING section 6). D_809A4060's entries hold MM3D's collision header and model indices in place of
 * mm's pointers. func_809A3A48 clears unk_16E with one memset where mm zeroes [1], [2], [3] and [0] in turn.
 * ObjPzlblock_Update: MM3D also makes the block's model (func_003B9C2C, kept in self->model), takes the collision
 * header from the actor's object through FUN_00334434, and stores the object slot through thisx where mm writes
 * this->dyna.actor (the same pointer; the game keeps that argument register for it). */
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

    CopyF32(&self->dyna.actor.world.pos.y, &self->dyna.actor.home.pos.y);
    Actor_UpdateBgCheckInfo(play, &self->dyna.actor, 15.0f, 30.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);

    if (Object_IsLoaded(&play->objectCtx, self->objectSlot)) {
        ObjPzlblockStruct* sp2C = &D_809A4060[OBJPZLBLOCK_GET_1000(&self->dyna.actor)];

        thisx->objectSlot = self->objectSlot;
        Actor_SetObjectDependency(play, &self->dyna.actor);
        self->model = func_003B9C2C(&self->dyna.actor, play, sp2C->modelIndex, 1);
        DynaPolyActor_LoadMesh(play, &self->dyna,
                               (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, sp2C->colHeaderIndex));
        self->dyna.actor.update = func_809A3E58;
        self->dyna.actor.draw = func_809A3F0C;
    }
}

#ifdef NON_MATCHING
// 3 words off: the game saves self in r4 before reserving the matrix and forms &modelMtx from r4 after
// `mov r0, sp`; armcc forms it from r0 first, as in FUN_004c7334 (En_Vase), whose game code does the same.
void func_809A3F0C(Actor* thisx, PlayState* play) {
    ObjPzlblock* self = (ObjPzlblock*)thisx;
    MtxF mtx;

    FUN_001fe8a0(&mtx, &thisx->modelMtx);
    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
#endif
}
