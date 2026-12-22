/* armcc 5.04 b82 matched TU. */
/* FUN_0042762c (0x42762C): calls FUN_002a2a28 with itself, its second argument, the skeleton at +0x1FC, 0x2C0CF0,
 * FUN_00412480 and 1. Written from the game's code. */
#include "global.h"

typedef struct Unk42762C {
    /* 0x000 */ char unk_000[0x1FC];
    /* 0x1FC */ SkelAnime skelAnime;
} Unk42762C;

extern "C" {

void FUN_002a2a28(Unk42762C* self, PlayState* play, SkelAnime* skelAnime, void* a, void* b, s32 c); // 0x2A2A28
void FUN_00412480(void);                                                                            // 0x412480

void FUN_0042762c(Unk42762C* self, PlayState* play) {
    FUN_002a2a28(self, play, &self->skelAnime, (void*)0x2C0CF0, (void*)FUN_00412480, 1);
}
}
