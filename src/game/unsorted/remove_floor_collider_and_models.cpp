/* armcc 5.04 b82 matched TU. */
/* FUN_003faa5c (0x3FAA5C): removes its floor and collider and frees its models. FUN_004661f0 (0x4661F0): removes its
 * floor and collider and frees its models. Written from the game's code. */
#include "global.h"

struct Unk3FAA5C { /* 0x000 */
    DynaPolyActor dyna;
    char p0[4];
    ColliderCylinder collider;
    char p[0x3B0 - 0x210 - sizeof(ColliderCylinder)];
    void* unk_3B0;
    void* unk_3B4[6];
};

struct Unk4661F0 { /* 0x000 */
    DynaPolyActor dyna;
    ColliderCylinder collider;
    char p[0x370 - 0x20C - sizeof(ColliderCylinder)];
    void* unk_370[4];
    void* unk_380;
};

extern "C" {

void FUN_003faa5c(Actor* thisx, PlayState* play) {
    Unk3FAA5C* self = (Unk3FAA5C*)thisx;
    s32 i;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    Collider_DestroyCylinder(play, &self->collider);
    FUN_004d196c(thisx, &self->unk_3B0, NULL);
    for (i = 0; i < 6; i++) {
        FUN_004d196c(thisx, &self->unk_3B4[i], NULL);
    }
}

void FUN_004661f0(Actor* thisx, PlayState* play) {
    Unk4661F0* self = (Unk4661F0*)thisx;
    s32 i;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    Collider_DestroyCylinder(play, &self->collider);
    for (i = 0; i < 4; i++) {
        FUN_004d196c(thisx, &self->unk_370[i], NULL);
    }
    if (thisx->params & 1) {
        FUN_004d196c(thisx, &self->unk_380, NULL);
    }
}
}
