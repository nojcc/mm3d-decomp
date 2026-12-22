/* armcc 5.04 b82 matched TU. */
/* FUN_001f4990 (0x1F4990): frees the buffer at +8 of entry i (0xAC bytes each) from the heap at DAT_0072f7f0, when it
 * is set. Written from the game's code. */
#include "global.h"

typedef struct Unk1F4990Entry {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ void* buffer;
    /* 0x0C */ char unk_0C[0xA0];
} Unk1F4990Entry;

typedef struct Unk1F4990 {
    /* 0x0 */ Unk1F4990Entry entries[1];
} Unk1F4990;

extern "C" {

void FUN_001fdb90(void* heap, void* ptr); // 0x1FDB90

void FUN_001f4990(Unk1F4990* self, s32 i) {
    if (self->entries[i].buffer != NULL) {
        FUN_001fdb90(DAT_0072f7f0, self->entries[i].buffer);
    }
}
}
