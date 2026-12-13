/* armcc 5.04 b82. NON_MATCHING: see BgIkanaBombwall_Init. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Ikana_Bombwall/z_bg_ikana_bombwall.c.
 * BgIkanaBombwall_Init. `this` is `self`.
 * MM3D's: the mesh is FUN_00334434, index 1 for the plain tile and 0 for the other, and each branch
 * loads a model with FUN_001f4fec (index 4 and 0) before its action. */
#include "game/actors/Bg_Ikana_Bombwall/z_bg_ikana_bombwall.h"

extern "C" {

#ifdef NON_MATCHING
// 23 off, same length. play is in r7 where the game keeps it in r5, and the tile bit is in r5 where the
// game keeps it in r6. From the init chain on, the operations match.
void BgIkanaBombwall_Init(Actor* thisx, PlayState* play) {
    BgIkanaBombwall* self = (BgIkanaBombwall*)thisx;
    s32 kind = BGIKANABOMBWALL_GET_100(&self->dyna.actor);
    ColliderCylinderInit* cylinderInit;
    s32 meshIndex;

    Actor_ProcessInitChain(&self->dyna.actor, sBgIkanaBombwallInitChain);
    DynaPolyActor_Init(&self->dyna, 0);
    Collider_InitCylinder(play, &self->collider);
    if (Flags_GetSwitch(play, BGIKANABOMBWALL_GET_SWITCH_FLAG(&self->dyna.actor))) {
        Actor_Kill(&self->dyna.actor);
        return;
    }
    if (kind == 0) {
        cylinderInit = &sBgIkanaBombwallCylinder1;
        meshIndex = 1;
    } else {
        cylinderInit = &sBgIkanaBombwallCylinder2;
        meshIndex = 0;
    }
    DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, meshIndex));
    Collider_SetCylinder(play, &self->collider, &self->dyna.actor, cylinderInit);
    Collider_UpdateCylinder(&self->dyna.actor, &self->collider);
    if (kind == 0) {
        FUN_001f4fec(&self->dyna.actor, play, &self->model, 4, NULL);
        self->actionFunc = func_80BD4F2C;
    } else {
        FUN_001f4fec(&self->dyna.actor, play, &self->model, 0, NULL);
        self->actionFunc = FUN_0028428c;
    }
}
#endif

#ifdef NON_MATCHING
// 9 off, one short. The null check is predicated, and the distance compare has its operands swapped.
// The cutscene setup matches: Queue's second argument is 1, and the distance is 75 squared.
void func_80BD4F2C(BgIkanaBombwall* self, PlayState* play) {
    if (self->collider.base.acFlags & AC_HIT) {
        if ((self->collider.base.ac != NULL) &&
            (Math3D_Vec3fDistSq(&self->dyna.actor.world.pos, &self->collider.base.ac->world.pos) < SQ(75.0f))) {
            self->dyna.actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
            CutsceneManager_Queue(self->dyna.actor.csId, 1);
            self->actionFunc = FUN_0046dbd4;
            return;
        }
    }
    CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
}
#endif

#ifdef NON_MATCHING
// 8 off, same length. The csId test is >= 0, which is the game's cmp #0. The miss is the prologue:
// the game loads params before moving this to r4, so the tile bit and the timer stay in r1.
void func_80BD5134(BgIkanaBombwall* self, PlayState* play) {
    if (!BGIKANABOMBWALL_GET_100(&self->dyna.actor)) {
        self->unk_1AC--;
        if (self->unk_1AC <= 0) {
            CutsceneManager_Stop(self->dyna.actor.csId);
            Actor_Kill(&self->dyna.actor);
        }
    } else if (self->dyna.actor.csId >= 0) {
        if (CutsceneManager_GetCurrentCsId() != self->dyna.actor.csId) {
            Actor_Kill(&self->dyna.actor);
        }
    } else {
        Actor_Kill(&self->dyna.actor);
    }
}
#endif
}
