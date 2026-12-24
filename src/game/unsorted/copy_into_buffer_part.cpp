/* armcc 5.04 b82 matched TU. */
/* FUN_001996cc (0x1996CC): copies the values into the buffer's part, and waits. Written from the game's code. */
#include "global.h"
#include "sdk/time.h"

struct Unk1996CCBuffer {
    u32 ids[6];
    u8 twice, which;
};
struct Unk1996CCInfo {
    char x[44];
    u32 size, offset;
    u32 y;
    s32 count;
};
typedef struct Unk1996CC {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ Unk1996CCBuffer* bufs;
    /* 0x0C */ char unk_0C[0xC];
    /* 0x18 */ Unk1996CCInfo* info;
} Unk1996CC;

extern "C" {

static inline u32 Id(Unk1996CCBuffer* b) {
    if (b->twice == 1) {
        return b->ids[b->which & 1];
    }
    return b->ids[0];
}
void FUN_001996cc(Unk1996CC* self, s32 size, const void* data) {
    Unk1996CCInfo* info = self->info;

    if (info->count >= size) {
        FUN_0016af44(0x8892, Id(self->bufs));
        FUN_001bde88(0x8892, info->size + info->offset, size, data);
        FUN_00151b7c(100000);
    }
}
}
