// The second of the two loaders FUN_0014ed64 makes (0x1C bytes): two models with their draw lists and texture
// samplers, from the table at 0x61D3E4. No assert string names it, so the names are placeholders.
#ifndef MM3D_UNK_168050_H
#define MM3D_UNK_168050_H

#include "global.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c740.h"
#include "unk_79cec0.h"

// An entry of the table at 0x61D3E4.
typedef struct Unk61D3E4 {
    /* 0x000 */ s32 textureIndex;
    /* 0x004 */ u16 objectId;
    /* 0x006 */ char unk_006[0xE];
    /* 0x014 */ s32 unk_014;      // FUN_001b6714 passes it to FUN_001b3074
    /* 0x018 */ char desc[0x120]; // the draw list's description; FUN_00194bd4 copies 0x1CC bytes from here
    /* 0x138 */ Unk1F1EBCDesc samplerDesc;
} Unk61D3E4;                    // size = 0x160
extern Unk61D3E4 D_0061D3E4[2]; // 0x0061D3E4

// What FUN_001b6714 reads of a model.
typedef struct Unk168050Obj {
    /* 0x000 */ char unk_000[0x2C8];
    /* 0x2C8 */ s32 unk_2C8;
} Unk168050Obj;

// FUN_00168050 fills it in.
typedef struct Unk168050 {
    Unk168050(); // 0x168284

    /* 0x00 */ Unk168050Obj* unk_00[2]; // the models
    /* 0x08 */ Unk79CEC0* unk_08[2];
    /* 0x10 */ Unk1F202C* unk_10[2];
    /* 0x18 */ u8 unk_18[2]; // the model is shown (FUN_001b6714)
} Unk168050;                 // size = 0x1C

#endif
