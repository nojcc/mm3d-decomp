/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Blockstop/z_obj_blockstop.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the parameter, which is
 * declared as the ObjBlockstop it is rather than cast from Actor. CutsceneManager_IsNext's second argument is 0
 * and CutsceneManager_Queue's is 1. */
#include "game/actors/Obj_Blockstop/z_obj_blockstop.h"

extern "C" {

void ObjBlockstop_Init(ObjBlockstop* self, PlayState* play) {
    if (Flags_GetSwitch(play, OBJBLOCKSTOP_GET_SWITCH_FLAG(&self->actor))) {
        Actor_Kill(&self->actor);
    }
    self->actionFunc = ObjBlockstop_CheckForBlock;
}
void ObjBlockstop_CheckForBlock(ObjBlockstop* self, PlayState* play) {
    Actor* prop = play->actorCtx.actorLists[ACTORCAT_PROP].head;

    while (prop != NULL) {
        if ((prop->id == ACTOR_OBJ_OSHIHIKI) && (fabsf(prop->world.pos.x - self->actor.world.pos.x) < 20.0f) &&
            (fabsf(prop->world.pos.z - self->actor.world.pos.z) < 20.0f) &&
            (fabsf(prop->world.pos.y - self->actor.world.pos.y) < 20.0f)) {

            s32 params = OBJOSHIHIKI_GET_F(prop);
            if (params < 3) {
                CutsceneManager_Queue(self->actor.csId, 1);
                self->actionFunc = ObjBlockstop_TryPlayCutscene;
            }
        }
        prop = prop->next;
    }
}

void ObjBlockstop_TryPlayCutscene(ObjBlockstop* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        Flags_SetSwitch(play, OBJBLOCKSTOP_GET_SWITCH_FLAG(&self->actor));
        if (CutsceneManager_GetLength(self->actor.csId) != -1) {
            CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        }
        Actor_Kill(&self->actor);
        return;
    }
    CutsceneManager_Queue(self->actor.csId, 1);
}
}
