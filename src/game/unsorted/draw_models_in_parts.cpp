/* armcc 5.04 b82 matched TU. */
/* FUN_00177c88 (0x177C88): draws the models it has. Written from the game's code. */
#include "global.h"

struct Unk177C88Part {
    /* 0x00 */ void* model;
    /* 0x04 */ char unk_04[0x40];
};

struct Unk177C88 {
    /* 0x00 */ char unk_00[0x7];
    /* 0x07 */ u8 count;
    /* 0x08 */ char unk_08[0x8];
    /* 0x10 */ void* unk_10;
    /* 0x14 */ char unk_14[0x4];
    /* 0x18 */ Unk177C88Part parts[1];
};

extern "C" {

void FUN_00177c88(PlayState* play, Unk177C88* self) {
    if (self->unk_10 != NULL) {
        void* mgr = FUN_001eea40();
        u8 i;

        for (i = 0; i < self->count; i++) {
            if (self->parts[i].model != NULL) {
                FUN_0020a8b8(mgr, self->parts[i].model, 0);
            }
        }
    }
}
}
