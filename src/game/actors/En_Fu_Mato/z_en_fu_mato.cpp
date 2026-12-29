/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Fu_Mato/z_en_fu_mato.c. Function bodies unchanged but for `this`, which is `self` in C++
 * as in zeldaret/oot3d; func_80ACE508 is static here because MM3D inlines it. */
#include "game/actors/En_Fu_Mato/z_en_fu_mato.h"

extern "C" {

static void func_80ACE508(EnFuMato* self) {
    self->actionFunc = func_80ACE51C;
}

void func_80ACE4C8(EnFuMato* self, PlayState* play) {
    EnFu* fu = (EnFu*)self->dyna.actor.parent;

    if ((fu->unk_54A == 0) && (fu->unk_542 == 0)) {
        func_80ACE508(self);
    }
}

void func_80ACE4B4(EnFuMato* self) {
    self->actionFunc = func_80ACE4C8;
}

#ifdef NON_MATCHING
// MM3D's: seven models are loaded, one and then six by the indices at 0x624818. 2 words off: two arguments are set in
// the other order (0x3FA960).
void EnFuMato_Init(Actor* thisx, PlayState* play) {
    EnFuMato* self = (EnFuMato*)thisx;
    CollisionHeader* colHeader = NULL;
    Actor* actor = play->actorCtx.actorLists[ACTORCAT_NPC].head;
    EnFu* fu;
    s32 i;

    DynaPolyActor_Init(&self->dyna, DYNA_TRANSFORM_POS | DYNA_TRANSFORM_ROT_Y);
    CollisionHeader_GetVirtual(FUN_00334434(thisx, play, 1), &colHeader);

    FUN_001f4fec(thisx, play, &self->model, 7, 0);
    for (i = 0; i < ARRAY_COUNT(self->models); i++) {
        FUN_001f4fec(thisx, play, &self->models[i], sEnFuMatoModelIndices[i], 0);
    }

    self->dyna.bgId = DynaPoly_SetBgActor(play, &play->colCtx.dyna, thisx, colHeader);
    Actor_SetScale(thisx, 0.1f);
    Collider_InitSphere(play, &self->collider);
    Collider_SetSphere(play, &self->collider, thisx, &sEnFuMatoSphereInit);
    self->collider.dim.worldSphere.radius = 20;

    while (actor != NULL) {
        if (actor->id == ACTOR_EN_FU) {
            self->dyna.actor.parent = actor;
            break;
        }
        actor = actor->next;
    }

    if (actor == NULL) {
        Actor_Kill(thisx);
        return;
    }

    fu = (EnFu*)self->dyna.actor.parent;
    if (fu->unk_542 == 2) {
        self->collider.elem.elemMaterial = ELEM_MATERIAL_UNK0;
        self->collider.dim.worldSphere.radius = 30;
    } else {
        self->collider.dim.worldSphere.radius = 17;
        self->unk_3D4 = fu->pathPoints;
        self->unk_3D0 = fu->unk_520;
        self->unk_3CC = self->dyna.actor.params;
    }

    self->unk_302 = 0;
    self->unk_304 = 0;
    func_80ACE4B4(self);
}
#endif
}
