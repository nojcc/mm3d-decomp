// What FUN_001934a4 returns: the sound frames' threads. Written from the game's code.
#ifndef MM3D_UNK_1934A4_H
#define MM3D_UNK_1934A4_H

#include "global.h"

typedef struct Unk1934A4 {
    /* 0x00 */ char unk_00[0xF];
    /* 0x0F */ u8 running; // FUN_001b4678 ends once it is clear
    /* 0x10 */ char unk_10[0x18];
    /* 0x28 */ void (*callback)(void* arg);
    /* 0x2C */ void* callbackArg;
    /* 0x30 */ char unk_30[0x10];
    /* 0x40 */ OsLightEvent start;
    /* 0x48 */ OsLightEvent done;
} Unk1934A4;

extern "C" {
Unk1934A4* FUN_001934a4(void* arg); // 0x1934A4
}

#endif
