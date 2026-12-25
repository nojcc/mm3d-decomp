/* RVCT 4.1 b1049 matched TU. */
/* FUN_001d698c (0x1D698C): queues a buffer on one of a group's voices, and keeps it when asked to. FUN_001cb8ec
 * (0x1CB8EC): frees the index an effect took. Written from the game's code. */
#include "sdk/sound.h"

extern "C" {

bool FUN_001cb8ec(Unk7C16F8* self, s32 kind, s32 index) {
    self->taken[kind][index] = false;
    return true;
}

void FUN_001d698c(Unk1D698C* self, s32 i, void* buffer, s32 keep) {
    FUN_001dcec4(self->voices[i], buffer);
    if (keep) {
        self->buffer = buffer;
    }
}
}
