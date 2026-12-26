/* RVCT 4.1 b1049 matched TU. */
/* A sequence's variables. FUN_005d79f0 (0x5D79F0) gives where one of a track's 16 is, or NULL past the end;
 * FUN_005d9de4 (0x5D9DE4) gives one of its voice's 16, or for 16 to 31 one of the 16 that all voices share;
 * FUN_0060d2ec (0x60D2EC) reads one of the voice's; FUN_001c3e60 (0x1C3E60) sets one that
 * all voices share. Written from the game's code. */
#include "sound/voice.h"

extern "C" {

volatile s16* FUN_005d79f0(Unk63B520* self, s32 index) {
    if (index < 16) {
        return &self->unk_10C[index];
    }
    return NULL;
}

volatile s16* FUN_005d9de4(Unk1B5E04* self, s32 index) {
    if (index < 16) {
        return &self->unk_D0[index];
    }
    if (index < 32) {
        return &D_007C4B24[index - 16];
    }
    return NULL;
}

s32 FUN_0060d2ec(Unk1B5E04* self, s32 index) {
    return self->unk_D0[index];
}

void FUN_001c3e60(s32 index, s16 value) {
    D_007C4B24[index] = value;
}
}
