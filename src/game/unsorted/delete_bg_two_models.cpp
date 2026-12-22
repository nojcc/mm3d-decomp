/* armcc 5.04 b82 matched TU. */
/* FUN_003d51e0 (0x3D51E0): deletes the BgActor whose id is at +0x1F8 and frees the models at +0x214 and +0x218. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk3D51E0 {
    /* 0x0 */ char unk_0[0x1F8];
    /* 0x1F8 */ s32 bgId;
    /* 0x1FC */ char unk_1FC[0x18];
    /* 0x214 */ void* models[2];
} Unk3D51E0;

extern "C" {

void FUN_003d51e0(Unk3D51E0* self, PlayState* play) {
    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->bgId);
    func_0048E654(&self->models[0]);
    func_0048E654(&self->models[1]);
}
}
