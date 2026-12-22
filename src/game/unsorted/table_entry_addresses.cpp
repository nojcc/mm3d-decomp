/* armcc 5.04 b82 matched TU. */
/* FUN_0060c6f0 (0x60C6F0): reads an offset with FUN_001bd83c from +0x14 (with 8) and returns its argument plus it,
 * or NULL when that fails. FUN_0060bd14 (0x60BD14): finds entry 9 of the table at +0x0 with FUN_001bd83c and returns
 * the address its offset word points to, or D_006B0990 when there is none. FUN_00198c58 (0x198C58): finds entry 9 of
 * the table at +0x4 with FUN_001bd83c and returns the address its offset word points to, or D_006B0990 when there is
 * none. Written from the game's code. */
#include "global.h"

typedef struct Unk60C6F0 {
    /* 0x0 */ char unk_0[0x14];
    /* 0x14 */ u32 unk_14;
} Unk60C6F0;

typedef struct Unk60BD14 {
    /* 0x0 */ u32 unk_0;
} Unk60BD14;

typedef struct Unk198C58 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 unk_4;
} Unk198C58;

extern "C" {

s32 FUN_001bd83c(u32* p, u32* out, s32 arg); // 0x1BD83C

u8* FUN_0060c6f0(Unk60C6F0* self) {
    u32 offset;

    if (FUN_001bd83c(&self->unk_14, &offset, 8)) {
        return (u8*)self + offset;
    }
    return NULL;
}

extern u8 D_006B0990;
s32 FUN_001bd83c(u32* p, u32* out, s32 arg); // 0x1BD83C

u8* FUN_0060bd14(Unk60BD14* self) {
    u32 offset;
    u8* entry;

    if (!FUN_001bd83c(&self->unk_0, &offset, 9)) {
        return &D_006B0990;
    }
    entry = (u8*)self + offset;
    return entry + *(u32*)(entry + 4);
}

extern u8 D_006B0990;
s32 FUN_001bd83c(u32* p, u32* out, s32 arg); // 0x1BD83C

u8* FUN_00198c58(Unk198C58* self) {
    u32 offset;
    u8* entry;

    if (!FUN_001bd83c(&self->unk_4, &offset, 9)) {
        return &D_006B0990;
    }
    entry = (u8*)self + offset;
    return entry + *(u32*)(entry + 4);
}
}
