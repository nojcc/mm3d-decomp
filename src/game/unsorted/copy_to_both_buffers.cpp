/* armcc 5.04 b82 matched TU. */
/* FUN_00132b34 (0x132B34): stores the size at +0x10, copies its source to the buffer at +4 and, when the byte at +0x18
 * is set, to the buffer at +8 too. Written from the game's code. */
#include "global.h"

typedef struct Unk132B34 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ void* unk_4;
    /* 0x8 */ void* unk_8;
    /* 0xC */ char unk_C[0x4];
    /* 0x10 */ u32 size;
    /* 0x14 */ char unk_14[0x4];
    /* 0x18 */ u8 unk_18;
} Unk132B34;

extern "C" {

void FUN_00132b34(Unk132B34* self, const void* src, u32 size) {
    self->size = size;
    memcpy(self->unk_4, src, size);
    if (self->unk_18) {
        memcpy(self->unk_8, src, self->size);
    }
}
}
