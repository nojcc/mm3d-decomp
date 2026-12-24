/* armcc 5.04 b82 matched TU. */
/* FUN_005e52e8 (0x5E52E8): readies the drawer, once. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063bc80.h"
#include <new>

typedef struct Unk5E52E8 {
    /* 0x00 */ u32 size;
    /* 0x04 */ u8 a;
    /* 0x05 */ char unk_05[0x1];
    /* 0x06 */ u8 ready;
    /* 0x07 */ char unk_07[0x5];
    /* 0x0C */ Unk12593C* buf;
} Unk5E52E8;

extern "C" {

void FUN_005e52e8(Unk5E52E8* self, u32 size) {
    if (self->ready == 0) {
        self->size = size;
        self->a = 0;
        FUN_005e5354(self);
        FUN_005e5454(self);
        self->buf = new (FUN_001ccdb4()->Alloc(sizeof(Unk12593C))) Unk12593C();
        FUN_005ec778(self->buf, 0, 0x2800, 1);
        self->ready = 1;
    }
}
}
