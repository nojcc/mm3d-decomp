/* armcc 5.04 b82 matched TU. */
/* FUN_004b364c (0x4B364C): removes its floor and colliders and frees its models. Written from the game's code. */
#include "global.h"

struct Unk4B364C { /* 0x000 */
    DynaPolyActor dyna;
    ColliderTris tris;
    char p[0x568 - 0x20C - sizeof(ColliderTris)];
    ColliderQuad quads[2];
    char p2[0x67C - 0x568 - 2 * sizeof(ColliderQuad)];
    void* unk_67C;
    void* unk_680;
    void* unk_684;
};

extern "C" {

void FUN_004b364c(Unk4B364C* self, PlayState* play) {
    s32 i;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    Collider_DestroyTris(play, &self->tris);
    for (i = 0; i < 2; i++) {
        Collider_DestroyCylinder(play, (ColliderCylinder*)&self->quads[i]);
    }
    FUN_004d196c(&self->dyna.actor, &self->unk_67C, &self->unk_680, &self->unk_684, NULL);
}
}
