/* armcc 5.04 b82 matched TU. */
/* FUN_00614410 (0x614410): adds its argument to the word at +0x1AC. Written from the game's code. */
#include "global.h"

typedef struct Unk614410 {
    /* 0x000 */ char unk_000[0x1AC];
    /* 0x1AC */ s32 unk_1AC;
} Unk614410;

extern "C" {

void FUN_00614410(Unk614410* self, s32 amount) {
    self->unk_1AC += amount;
}
}
