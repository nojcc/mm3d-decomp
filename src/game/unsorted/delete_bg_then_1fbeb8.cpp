/* armcc 5.04 b82 matched TU. */
/* FUN_001fbe88 (0x1FBE88): deletes the BgActor whose id is at +0x1F8, then calls FUN_001fbeb8 with the word at +0x20C
 * and 0. Written from the game's code. */
#include "global.h"

typedef struct Unk1FBE88 {
    /* 0x0 */ char unk_0[0x1F8];
    /* 0x1F8 */ s32 bgId;
    /* 0x1FC */ char unk_1FC[0x10];
    /* 0x20C */ void* unk_20C;
} Unk1FBE88;

extern "C" {

void FUN_001fbeb8(Unk1FBE88* self, void* arg1, s32 arg2); // 0x1FBEB8

void FUN_001fbe88(Unk1FBE88* self, PlayState* play) {
    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->bgId);
    FUN_001fbeb8(self, self->unk_20C, 0);
}
}
