/* armcc 5.04 b82 matched TU. */
/* FUN_001419ec (0x1419EC): flips the buffer of its second argument, then stores its word at +0xC, its current buffer
 * twice and the object itself in its first argument's four words. Written from the game's code. */
#include "global.h"

typedef struct Unk156AB0 {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ u32 unk_C;
} Unk156AB0;

typedef struct Unk1419EC {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u8* unk_4;
    /* 0x8 */ u8* unk_8;
    /* 0xC */ Unk156AB0* unk_C;
} Unk1419EC;

extern "C" {

void FUN_00156ab0(Unk156AB0* self);            // 0x156AB0
u8* FUN_0015aa4c(Unk156AB0* self, s32 offset); // 0x15AA4C

void FUN_001419ec(Unk1419EC* self, Unk156AB0* buf) {
    u8* p;

    FUN_00156ab0(buf);
    p = FUN_0015aa4c(buf, 0);
    self->unk_0 = buf->unk_C;
    self->unk_4 = p;
    self->unk_8 = p;
    self->unk_C = buf;
}
}
