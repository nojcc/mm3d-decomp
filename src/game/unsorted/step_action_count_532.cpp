/* armcc 5.04 b82 matched TU. */
/* FUN_0041d2e8 (0x41D2E8): steps the skeleton with FUN_004cfab0, runs the function at +0x50C and counts the halfword at
 * +0x532 up. Written from the game's code. */
#include "global.h"

typedef struct Unk41D2E8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x288];
    /* 0x50C */ void (*actionFunc)(struct Unk41D2E8* self, PlayState* play);
    /* 0x510 */ char unk_510[0x22];
    /* 0x532 */ u16 timer;
} Unk41D2E8;

extern "C" {

void FUN_0041d2e8(Unk41D2E8* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    self->actionFunc(self, play);
    self->timer++;
}
}
