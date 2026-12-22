/* armcc 5.04 b82 matched TU. */
/* FUN_0049660c (0x49660C): deletes the BgActor whose id is at +0x1F8 from the play state's DynaPoly. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk49660C {
    /* 0x0 */ char unk_0[0x1F8];
    /* 0x1F8 */ s32 bgId;
} Unk49660C;

extern "C" {

void FUN_0049660c(Unk49660C* self, PlayState* play) {
    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->bgId);
}
}
