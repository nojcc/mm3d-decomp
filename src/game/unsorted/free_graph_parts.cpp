/* armcc 5.04 b82 matched TU. */
/* FUN_0014f70c (0x14F70C): frees the graph's parts and its block. Written from the game's code. */
#include "global.h"

typedef struct Unk14F70C {
    /* 0x0000 */ char unk_0000[0x1F0];
    /* 0x01F0 */ void* unk_01F0;
    /* 0x01F4 */ char unk_01F4[4];
    /* 0x01F8 */ char unk_01F8[0x98];
    /* 0x0290 */ char unk_0290[4];
    /* 0x0294 */ char unk_0294[0x417A];
    /* 0x440E */ u8 unk_440E;
} Unk14F70C;

extern "C" {

void FUN_0014f70c(Unk14F70C* self) {
    FUN_0017f85c(self);
    FUN_00169b30(self);
    FUN_0016979c(self->unk_0290);
    FUN_0016999c(self->unk_0290);
    if (self->unk_01F0 != NULL) {
        FUN_001e456c(self->unk_01F4);
        FUN_00161570(self->unk_01F4);
        FUN_001dace8(D_0072F7F0, self->unk_01F0);
        self->unk_01F0 = NULL;
    }
    self->unk_440E = 0;
}
}
