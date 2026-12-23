/* armcc 5.04 b82 matched TU. */
/* FUN_00439624 (0x439624): removes its floor and frees its models. Written from the game's code. */
#include "global.h"

struct Unk439624 { /* 0x000 */
    DynaPolyActor dyna;
    char p[0x7F8 - 0x20C];
    void* unk_7F8;
    void* unk_7FC[40];
};

extern "C" {

void FUN_00439624(Actor* thisx, PlayState* play) {
    Unk439624* self = (Unk439624*)thisx;
    s32 i;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    FUN_004d196c(thisx, &self->unk_7F8, NULL);
    for (i = 0; i < 40; i++) {
        FUN_004d196c(thisx, &self->unk_7FC[i], NULL);
    }
}
}
