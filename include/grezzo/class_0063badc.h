// The class whose vtable address point is 0x63BADC (header at 0x63BAD4): a texture object, 0x58 bytes, holding a
// `ctxb` file's 0x48-byte header from +0x4 (docs/ui.md). 0x124D6C makes one from a file's bytes; slot 0 (0x1406CC)
// makes the GPU texture. No assert string names the class.
#ifndef MM3D_CLASS_0063BADC_H
#define MM3D_CLASS_0063BADC_H

#include "global.h"
#include "grezzo/class_0063ba7c.h"

struct Unk63BADC {
    Unk63BADC();                                  // 0x166CF0
    Unk63BADC(void* data, u32 unk50, bool unk54); // Texture_InitFromCtxb, 0x124D6C
    ~Unk63BADC();                                 // 0x166D30
    virtual void vfunc_00(void* data);            // [0] 0x1406CC, Texture_Load
    virtual void vfunc_04();                      // [1] 0x1562F0
    virtual bool vfunc_08();                      // [2] 0x6106E4: whether unk_4C is set

    void* GetUnk4C(); // one instruction: the linker put the load in place of the call (FUN_00475800, FUN_004e7654)

    /* 0x04 */ u32 header[0x12]; // the ctxb file's header
    /* 0x4C */ void* unk_4C;     // a block FUN_00166cc4 releases
    /* 0x50 */ u32 unk_50;       // Unk1D6F7C.unk_190, from the constructor
    /* 0x54 */ u8 unk_54;
}; // size = 0x58

extern "C" void FUN_00166cc4(Unk63BADC* self); // 0x166CC4: releases unk_4C

#endif
