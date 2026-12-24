/* armcc 5.04 b82 matched TU. */
/* FUN_001d0d28 (0x1D0D28): clears the sound's waves when it was started. Written from the game's code. */
#include "global.h"

struct Unk1D0D28 {
    void* waves[2];
    s32 count;
    char x[9];
    u8 unk_15, unk_16, unk_17, unk_18;
};

extern "C" {

static inline void ClearWaves(Unk1D0D28* s) {
    for (s32 i = 0; i < s->count; i++) {
        if (s->waves[i] != NULL) {
            FUN_001d688c(s->waves[i], 1);
        }
    }
}

void FUN_001d0d28(Unk1D0D28* self) {
    if (self->unk_16) {
        ClearWaves(self);
        self->unk_16 = 0;
    }
    self->unk_18 = 0;
    self->unk_17 = 0;
    self->unk_15 = 0;
}
}
