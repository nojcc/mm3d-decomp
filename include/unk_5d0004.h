// The software keyboard's settings, as far as FUN_005b9014 touches them.
#ifndef MM3D_UNK_5D0004_H
#define MM3D_UNK_5D0004_H

#include "global.h"

// What FUN_005d0004 clears and FUN_005d017c is given: 0x400 bytes, as far as this function touches them.
typedef struct Unk5D0004 {
    /* 0x000 */ s32 unk_000;
    /* 0x004 */ s32 unk_004;
    /* 0x008 */ s32 unk_008;
    /* 0x00C */ char unk_00C[0x8];
    /* 0x014 */ s32 unk_014;
    /* 0x018 */ u32 unk_018;
    /* 0x01C */ char unk_01C[0x4];
    /* 0x020 */ u16 unk_020;
    /* 0x022 */ char unk_022[0x6E];
    /* 0x090 */ u16 unk_090[0x41];
    /* 0x112 */ u8 unk_112;
    /* 0x113 */ u8 unk_113;
    /* 0x114 */ u8 unk_114;
    /* 0x115 */ char unk_115[0x7];
    /* 0x11C */ u8 unk_11C;
    /* 0x11D */ char unk_11D[0x1B];
    /* 0x138 */ s32 unk_138;
    /* 0x13C */ char unk_13C[0x8];
    /* 0x144 */ s32 unk_144;
    /* 0x148 */ char unk_148[0x2B8];
} Unk5D0004; // size = 0x400

extern "C" {
void FUN_005d0004(Unk5D0004* config);                    // 0x5D0004: clears it
s32 FUN_005d00e0(Unk5D0004* config, s32 arg1, s32 arg2); // 0x5D00E0: the memory it needs
void FUN_005d017c(s32* result, Unk5D0004* config, void* memory, s32 size, u16* text, void* arg5, void* arg6, void* arg7,
                  void* arg8); // 0x5D017C
}

#endif
