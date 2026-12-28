// A pair of command lists that are filled in turn, with where the filled one starts and how much of it was used.
// Graph has two, at +0xD4 and +0x118.
#ifndef MM3D_GREZZO_UNK_12522C_H
#define MM3D_GREZZO_UNK_12522C_H

#include "types.h"

struct Unk12522C {
    /* 0x00 */ u32 previousList; // the list bound before this one (nngx's parameter 0x207)
    /* 0x04 */ u32 lists[2];
    /* 0x0C */ s32 index; // the list being filled
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ s32 used;
    /* 0x18 */ s32 unk_18; // used up to the address FUN_00132b0c gives, or 0
    /* 0x1C */ u32 unk_1C;
    /* 0x20 */ u32 unk_20;
    /* 0x24 */ u32 start;
    /* 0x28 */ u32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30; // the commands are added to the bound list instead of running the filled list
    /* 0x31 */ u8 initialized;
    /* 0x34 */ s32 size;         // of each list's storage
    /* 0x38 */ s32 requestCount; // of each list
    /* 0x3C */ u32 maxUsed;
    /* 0x40 */ char unk_40[0x4];
}; // size = 0x44

extern "C" {
void FUN_00115af8(Unk12522C* self, s32 size, s32 requestCount, u8 flag, s32 arg5); // 0x115AF8: sets the pair up
void FUN_0012522c(Unk12522C* self);                                                // 0x12522C: submits the filled list
void FUN_0012531c(Unk12522C* self); // 0x12531C: ends the list being filled
void FUN_00125404(Unk12522C* self); // 0x125404: moves to the other list
}

#endif
