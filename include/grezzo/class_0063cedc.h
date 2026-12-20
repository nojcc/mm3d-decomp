// The class whose vtable address point is 0x63CEDC (header at 0x63CED4): a holder of a texture at +0xC. Its destructor
// (0x603924) releases the texture through FUN_001562f0 while loaded is set and then destroys it (FUN_00166d30);
// slot 2 (0x6038D0) calls slot 3, loads the texture (Texture_Load) and sets loaded; slot 3 (0x60390C) releases it.
// No assert string names it.
#ifndef MM3D_CLASS_0063CEDC_H
#define MM3D_CLASS_0063CEDC_H

#include "global.h"

extern "C" {
void FUN_001562f0(void* texture);            // 0x1562F0: frees what the texture holds at +0x4C and clears it
void Texture_Load(void* texture, void* arg); // 0x1406CC
}

struct Unk63CEDC {
    virtual ~Unk63CEDC();             // [0] 0x603924, [1] 0
    virtual void vfunc_08(void* arg); // [2] 0x6038D0: loads the texture
    virtual void vfunc_0C();          // [3] 0x60390C: releases it while loaded

    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ char texture[0x54];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ char unk_61[0x3];
    /* 0x64 */ u8 loaded;
};

#endif
