/* RVCT 4.1 b1049 matched TU. */
/* FUN_001379b4 (0x1379B4): returns the block after the header's words to its heap. No assert string names the
 * file, so the name is a placeholder. Written from the game's code. */
#include "global.h"

typedef struct Unk1379B4H {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ u32 unk_08;
} Unk1379B4H;

typedef struct Unk1379B4 {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ u32 unk_30;
    /* 0x34 */ Unk1379B4H* unk_34;
} Unk1379B4;

struct Unk1379B4C {
    u32 a;
    void* p;
    u32 size;
    u32 flags;
};

extern "C" {

void FUN_001379b4(Unk1379B4* self, Unk1379B4C* c) {
    self->unk_34->unk_08 = ((u32)c->p + c->size - (u32)self->unk_34 - 24) >> 3;
    FUN_0016b9b8(c->p, c->size);
    c->flags |= 4;
    c->size = self->unk_30;
    self->unk_34 = NULL;
    self->unk_30 = 0;
}
}
