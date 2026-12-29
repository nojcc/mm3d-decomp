// The pool of enemies' effects (EnemyBasicEffectContainer.cpp, by the location records of its allocations), which
// FUN_00229e0c takes an effect from. Nothing in the game names its types, so the names are placeholders.
#ifndef MM3D_UNK_15817C_H
#define MM3D_UNK_15817C_H

#include "global.h"
#include "unk_79cec0.h"

struct Unk15817CNode {
    /* 0x00 */ u16 type;   // 11 while unused
    /* 0x02 */ s16 unk_02; // FUN_00229e0c counts it up (0x229E98)
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x0C */ void* func;   // FUN_00229e0c calls it (0x229E90)
    /* 0x10 */ Model* model; // FUN_0022d998 sets it, by type
    /* 0x14 */ char unk_14[0x18];
    /* 0x2C */ Unk15817CNode* prev;
    /* 0x30 */ Unk15817CNode* next;
}; // size = 0x34

struct Unk15817CDraw {
    /* 0x0 */ Unk79CEC0* list;
    /* 0x4 */ struct Unk1F202C* sampler;
    /* 0x8 */ void* drawer; // FUN_001fd604's
}; // size = 0xC

struct Unk15817C {
    /* 0x00 */ u32 count;
    /* 0x04 */ Unk15817CNode* nodes;
    /* 0x08 */ Unk15817CNode freeList;
    /* 0x3C */ Unk15817CNode list_3C;
    /* 0x70 */ Unk15817CNode list_70;
    /* 0xA4 */ Unk15817CDraw draw[4];
}; // size = 0xD4

extern "C" {
extern const Unk79CEC0Desc D_0064FBCC; // the draw lists' descriptions
extern const Unk79CEC0Desc D_0064FCE4;
extern const Unk79CEC0Desc D_0064FDFC;
extern const Unk1F1EBCDesc D_0061D34C; // the texture samplers' descriptions
extern const Unk1F1EBCDesc D_0061D374;
extern const Unk1F1EBCDesc D_0061D3BC;
extern const f32 D_0061D32C[]; // texture coordinates
extern const f32 D_0061D39C[];
}

#endif
