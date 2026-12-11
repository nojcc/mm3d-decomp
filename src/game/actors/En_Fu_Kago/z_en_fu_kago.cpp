/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fu_Kago/z_en_fu_kago.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits:
 * EnFuKago_Init loads its collision header through FUN_00334434(actor, play, 0) and makes its seven models with
 * FUN_001f4fec, the first with index 0 and the other six from sEnFuKagoModelIndices; the sphere's radius is a float;
 * ACTOR_EN_FU is MM3D's id. func_80ACF994 is inlined and static. */
#include "game/actors/En_Fu_Kago/z_en_fu_kago.h"

extern "C" {

#ifdef NON_MATCHING
// EnFuKago_Init: the game loads the NPC list head through a pool literal (0x20F4) where armcc folds it into an add and
// a load, and it sets up DynaPoly_SetBgActor's first argument one instruction earlier.
static void func_80ACF994(EnFuKago* self) {
    self->actionFunc = func_80ACF9A8;
}

void EnFuKago_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    EnFuKago* self = (EnFuKago*)thisx;
    CollisionHeader* sp34 = NULL;
    Actor* npc = play->actorCtx.actorLists[ACTORCAT_NPC].head;
    s32 i;

    DynaPolyActor_Init(&self->dyna, DYNA_TRANSFORM_POS);
    CollisionHeader_GetVirtual(FUN_00334434(&self->dyna.actor, play, 0), &sp34);
    FUN_001f4fec(&self->dyna.actor, play, &self->model, 0, 0);
    for (i = 0; i < 6; i++) {
        FUN_001f4fec(&self->dyna.actor, play, &self->models[i], sEnFuKagoModelIndices[i], 0);
    }
    self->dyna.bgId = DynaPoly_SetBgActor(play, &play->colCtx.dyna, &self->dyna.actor, sp34);
    Actor_SetScale(&self->dyna.actor, 0.1f);

    while (npc != NULL) {
        if (npc->id == ACTOR_EN_FU) {
            self->dyna.actor.parent = npc;
            break;
        }
        npc = npc->next;
    }

    if (npc == NULL) {
        Actor_Kill(&self->dyna.actor);
        return;
    }

    Collider_InitSphere(play, &self->collider);
    Collider_SetSphere(play, &self->collider, &self->dyna.actor, &sEnFuKagoSphereInit);
    self->collider.dim.worldSphere.radius = 10;
    self->unk_33A = 0;
    self->unk_33C = 0;
    self->dyna.actor.colChkInfo.health = 1;
    func_80ACF994(self);
}
#endif

} // extern "C"
