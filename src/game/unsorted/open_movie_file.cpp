/* armcc 5.04 b82 matched TU. */
/* FUN_0013470c (0x13470C): opens the movie's file and keeps who to tell. Written from the game's code. */
#include "global.h"

typedef struct Unk13470C {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u8 open;
    /* 0x08 */ s32 a;
    /* 0x0C */ s32 b;
    /* 0x10 */ void* arg;
} Unk13470C;

extern "C" {

void FUN_0013470c(Unk13470C* self, u32 a, u32 b, void* arg, u32 c) {
    void* m = FUN_00158ae0();
    void* n = FUN_00158ae0();

    if (self->open != 0) {
        FUN_001594a4(n);
        self->a = -1;
        self->b = -1;
        self->open = 0;
        self->arg = NULL;
    }
    if (FUN_00144454(m, a, b, c)) {
        self->arg = arg;
        self->open = 1;
    }
}
}
