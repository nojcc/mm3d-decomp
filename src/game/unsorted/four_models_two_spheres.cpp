/* armcc 5.04 b82 matched TU. */
/* FUN_003b1f14 (0x3B1F14): makes its four models, its collision and its two sphere colliders. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk3B1F14 {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderSphere collider1;
    /* 0x274 */ ColliderSphere collider2;
    /* 0x2DC */ char unk_2DC[0x1C];
    /* 0x2F8 */ struct Model* models[4];
} Unk3B1F14;

extern "C" {

void FUN_003b1f14(Unk3B1F14* self, PlayState* play) {
    DynaPolyActor_Init(&self->dyna, 0);
    FUN_001f4fec(&self->dyna.actor, play, &self->models[0], 1, &self->models[1], 0, &self->models[2], 3,
                 &self->models[3], 2, NULL);
    DynaPolyActor_LoadMesh(play, &self->dyna, (struct CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 0));
    Actor_SetScale(&self->dyna.actor, 0.08f);
    Collider_InitAndSetSphere(play, &self->collider1, &self->dyna.actor, &D_00689F28);
    Collider_InitAndSetSphere(play, &self->collider2, &self->dyna.actor, &D_00689F60);
    CollisionCheck_SetInfo2(&self->dyna.actor.colChkInfo, &D_00689F98.damageTable, &D_00689F98.info);
}
}
