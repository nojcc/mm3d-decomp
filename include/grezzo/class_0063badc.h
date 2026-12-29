// The class whose vtable address point is 0x63BADC (header at 0x63BAD4): a texture object, 0x58 bytes, holding a
// `ctxb` file's 0x48-byte header from +0x4 (docs/ui.md). 0x124D6C makes one from a file's bytes; slot 0 (0x1406CC)
// makes the GPU texture. No assert string names the class.
#ifndef MM3D_CLASS_0063BADC_H
#define MM3D_CLASS_0063BADC_H

#include "global.h"
#include "grezzo/class_0063ba7c.h"

// What FUN_0017d8cc makes a texture from. The fields are named from the values FUN_00144454 stores.
typedef struct Unk17D8CCDesc {
    /* 0x00 */ u32 size;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06;
    /* 0x08 */ u16 width;
    /* 0x0A */ u16 height;
    /* 0x0C */ u16 format;
    /* 0x0E */ u16 type;
    /* 0x10 */ u32 unk_10[5];
} Unk17D8CCDesc; // size = 0x24

struct Unk63BADC {
    Unk63BADC();                                  // 0x166CF0
    Unk63BADC(void* data, u32 unk50, bool unk54); // Texture_InitFromCtxb, 0x124D6C
    ~Unk63BADC();                                 // 0x166D30
    virtual void vfunc_00(void* data);            // [0] 0x1406CC, Texture_Load
    virtual void vfunc_04();                      // [1] 0x1562F0
    virtual bool vfunc_08();                      // [2] 0x6106E4: whether unk_4C is set

    // header + 0x24. One instruction, which the linker put in place of the call in FUN_005960ac; the argument 0 is
    // still in front of it (0x596114).
    const Unk17D8CCDesc* GetUnk28(s32);
    void* GetUnk4C(); // one instruction: the linker put the load in place of the call (FUN_00475800, FUN_004e7654)

    /* 0x04 */ u32 header[0x12]; // the ctxb file's header
    /* 0x4C */ void* unk_4C;     // a block FUN_00166cc4 releases
    /* 0x50 */ u32 unk_50;       // Unk1D6F7C.unk_190, from the constructor
    /* 0x54 */ u8 unk_54;
}; // size = 0x58

extern "C" void FUN_0017d8cc(Unk63BADC* self, const Unk17D8CCDesc* desc, void* data, s32 arg3); // 0x17D8CC
extern "C" void FUN_00166cc4(Unk63BADC* self); // 0x166CC4: releases unk_4C

#endif
