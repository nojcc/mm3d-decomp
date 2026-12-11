/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Ghaka/z_obj_ghaka.c: func_80B3C260 and ObjGhaka_Init (z_obj_ghaka.cpp's func_80B3C39C
 * no longer matches with them in its unit). Bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * ObjGhaka_Init (NON_MATCHING) takes its mesh from FUN_00334434(actor, play, 1) where mm's is
 * &object_ghaka_Colheader_003CD0, makes its model with FUN_001f4fec(actor, play, &model, 0, NULL) before
 * DynaPoly_SetBgActor, and inlines func_80B3C2C4 (static here), whose spawns pass MM3D's extra argument 1 and its id
 * for Bg_Goron_Oyu (0x18E), and func_80B3C260. */
#include "game/actors/Obj_Ghaka/z_obj_ghaka.h"

extern "C" {

void func_80B3C260(ObjGhaka* self) {
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_20_20)) {
        self->dyna.actor.world.pos.z = self->dyna.actor.home.pos.z + 100.0f;
    }
    self->actionFunc = func_80B3C39C;
}

#ifdef NON_MATCHING
// 40 words off: the game keeps play in r5 and 0 in r6 (armcc swaps them), stores bgId straight from r0, and writes
// the spawn's stack arguments with stm/strd in another order.
static void func_80B3C2C4(ObjGhaka* self, PlayState* play) {
    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_20_20)) {
        Actor_SpawnAsChildAndCutscene(&play->actorCtx, play, ACTOR_BG_GORON_OYU, 0.0f, 25.0f, 261.0f, 0, 0, 0, 0,
                                      self->dyna.actor.csId, self->dyna.actor.halfDaysBits, NULL, 1);
    } else {
        Actor_SpawnAsChildAndCutscene(&play->actorCtx, play, ACTOR_BG_GORON_OYU, 0.0f, 25.0f, 261.0f, 0, 0, 0, 1,
                                      CS_ID_NONE, self->dyna.actor.halfDaysBits, NULL, 1);
    }
}

void ObjGhaka_Init(Actor* thisx, PlayState* play) {
    ObjGhaka* self = (ObjGhaka*)thisx;
    s32 pad;
    CollisionHeader* colHeader = NULL;

    Actor_ProcessInitChain(&self->dyna.actor, sObjGhakaInitChain);
    Actor_SetScale(&self->dyna.actor, 0.1f);
    DynaPolyActor_Init(&self->dyna, DYNA_TRANSFORM_POS);
    CollisionHeader_GetVirtual(FUN_00334434(&self->dyna.actor, play, 1), &colHeader);
    FUN_001f4fec(&self->dyna.actor, play, &self->model, 0, NULL);
    self->dyna.bgId = DynaPoly_SetBgActor(play, &play->colCtx.dyna, &self->dyna.actor, colHeader);
    Actor_UpdateBgCheckInfo(play, &self->dyna.actor, 0.0f, 0.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);
    if (self->dyna.actor.floorPoly == NULL) {
        Actor_Kill(&self->dyna.actor);
    }
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_20_20)) {
        func_80B3C2C4(self, play);
    }
    func_80B3C260(self);
}
#endif
}
