/* armcc 5.04 b82 matched TU. */
/* FUN_005c7664 (0x5C7664): sets the first word and clears three groups of four floats. Written from the game's code. */
#include "global.h"

typedef struct Unk5C7664 {
    /* 0x00 */ void* unk_00;
    /* 0x04 */ char unk_04[0x30];
    /* 0x34 */ f32 unk_34[4];
    /* 0x44 */ f32 unk_44[4];
    /* 0x54 */ f32 unk_54[4];
} Unk5C7664;

extern "C" {

void FUN_005c7664(Unk5C7664* self, void* arg) {
    self->unk_00 = arg;
    for (s32 i = 0; i < 4; i++) {
        self->unk_54[i] = 0.0f;
        self->unk_44[i] = 0.0f;
        self->unk_34[i] = 0.0f;
    }
}
}
