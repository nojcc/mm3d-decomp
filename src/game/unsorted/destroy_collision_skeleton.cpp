/* armcc 5.04 b82 matched TU. */
/* FUN_0034cdc0 (0x34CDC0): removes its collision for three kinds and frees two skeletons. FUN_003c7b54 (0x3C7B54):
 * removes its collision if any and frees a model, the face animations and the skeleton. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk34CDC0 {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x12C];
    /* 0x338 */ SkelAnime skelAnime1;
    /* 0x3C4 */ char unk_3C4[0x45C];
    /* 0x820 */ SkelAnime skelAnime2;
} Unk34CDC0;

typedef struct Unk3C7B54 {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x4];
    /* 0x210 */ SkelAnime skelAnime;
    /* 0x29C */ char unk_29C[0x8F0];
    /* 0xB8C */ void* model;
    /* 0xB90 */ char unk_B90[0x67];
    /* 0xBF7 */ u8 hasCollision;
    /* 0xBF8 */ FaceAnimations faceAnims;
} Unk3C7B54;

extern "C" {

void FUN_0034cdc0(Actor* thisx, PlayState* play2) {
    Unk34CDC0* self = (Unk34CDC0*)thisx;
    PlayState* play = play2;

    if (self->dyna.actor.params == 2 || self->dyna.actor.params == 0 || self->dyna.actor.params == 1) {
        DynaPoly_DeleteBgActor(play2, &play->colCtx.dyna, self->dyna.bgId);
    }
    FUN_001fd148(&self->skelAnime1);
    FUN_001fd148(&self->skelAnime2);
}

void FUN_003c7b54(Actor* thisx, PlayState* play2) {
    Unk3C7B54* self = (Unk3C7B54*)thisx;
    PlayState* play = play2;

    if (self->hasCollision) {
        DynaPoly_DeleteBgActor(play2, &play->colCtx.dyna, self->dyna.bgId);
    }
    if (self->model != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), self->model);
        self->model = NULL;
    }
    self->faceAnims.Destroy();
    FUN_001fd148(&self->skelAnime);
}
}
