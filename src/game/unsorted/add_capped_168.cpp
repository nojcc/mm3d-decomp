/* armcc 5.04 b82 matched TU. */
/* FUN_005da600 (0x5DA600): adds its argument to the word at +0x168, capped at the word at +0x16C. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk5DA600 {
    /* 0x0 */ char unk_0[0x168];
    /* 0x168 */ s32 unk_168;
    /* 0x16C */ s32 unk_16C;
} Unk5DA600;

extern "C" {

void FUN_005da600(Unk5DA600* self, s32 amount) {
    self->unk_168 += amount;
    self->unk_168 = CLAMP_MAX(self->unk_168, self->unk_16C);
}
}
