/* armcc 5.04 b82 matched TU. */
/* FUN_0044d9a8 (0x44D9A8): finds which of its three actors has the collision asked for. FUN_004d5924 (0x4D5924):
 * sets bit 0 of the halfword at +0x216 in each of its three actors. Written from the game's code. */
#include "global.h"

typedef struct Unk44D9A8 {
    /* 0x0 */ char unk_0[0xF0B4];
    /* 0xF0B4 */ DynaPolyActor* parts[3];
} Unk44D9A8;

typedef struct Unk4D5924Part {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0xA];
    /* 0x216 */ u16 unk_216;
} Unk4D5924Part;

typedef struct Unk4D5924 {
    /* 0x0 */ char unk_0[0xF0B4];
    /* 0xF0B4 */ struct Unk4D5924Part* parts[3];
} Unk4D5924;

extern "C" {

DynaPolyActor* FUN_0044d9a8(Unk44D9A8* self, s32 bgId) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (self->parts[i] != NULL && self->parts[i]->bgId == bgId) {
            return self->parts[i];
        }
    }
    return NULL;
}

void FUN_004d5924(Unk4D5924* self) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (self->parts[i] != NULL) {
            self->parts[i]->unk_216 |= 1;
        }
    }
}
}
