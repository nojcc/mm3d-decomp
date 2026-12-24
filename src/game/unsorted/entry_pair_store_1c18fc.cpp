/* armcc 5.04 b82 matched TU. */
/* FUN_0019347c (0x19347C): stores two words in entry i of the arrays at +0x14 and +0x1C, then hands all three to
 * FUN_001c18fc with D_007C92B8. FUN_001cb960 (0x1CB960): clears entry i of the arrays at +0x14 and +0x1C, then hands
 * it to FUN_001c18fc with D_007C92B8. Written from the game's code. */
#include "sdk/sound.h"

extern "C" {

void FUN_0019347c(Unk19347C* self, s32 i, SoundMixFunc func, void* arg) {
    self->unk_14[i] = func;
    self->unk_1C[i] = arg;
    FUN_001c18fc(&D_007C92B8, i, func, arg);
}

void FUN_001cb960(Unk19347C* self, s32 i) {
    self->unk_14[i] = NULL;
    self->unk_1C[i] = NULL;
    FUN_001c18fc(&D_007C92B8, i, NULL, NULL);
}
}
