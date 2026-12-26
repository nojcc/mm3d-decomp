// The texture combiner's stages, from OpenGL's enums to the GPU's numbers (FUN_00141d58).
#ifndef MM3D_GREZZO_COMBINER_STAGES_H
#define MM3D_GREZZO_COMBINER_STAGES_H

#include "global.h"

#define COMBINER_STAGE_COUNT 6

// The members' order is read off the converters: FUN_00156e8c takes a source, FUN_00157a38 and FUN_00157b18 a color and
// an alpha operand, FUN_00157908 and FUN_001579a0 a color and an alpha combine mode, FUN_00156e64 a scale.
struct Unk141D58Src {
    /* 0x00 */ u16 combineRgb;
    /* 0x02 */ u16 combineAlpha;
    /* 0x04 */ u16 scaleRgb;
    /* 0x06 */ u16 scaleAlpha;
    /* 0x08 */ u16 unk_08; // FUN_00157b08 tests it and unk_0A against 0x8579
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ u16 sourceRgb[3];
    /* 0x12 */ u16 operandRgb[3];
    /* 0x18 */ u16 sourceAlpha[3];
    /* 0x1E */ u16 operandAlpha[3];
    /* 0x24 */ char unk_24[0x4];
}; // size = 0x28

struct Unk141D58Stage {
    /* 0x00 */ u8 sourceRgb[3];
    /* 0x03 */ u8 sourceAlpha[3];
    /* 0x06 */ u8 operandRgb[3];
    /* 0x09 */ u8 operandAlpha[3];
    /* 0x0C */ u8 combineRgb;
    /* 0x0D */ u8 combineAlpha;
    /* 0x0E */ u8 scaleRgb;
    /* 0x0F */ u8 scaleAlpha;
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 enabled;
    /* 0x13 */ u8 unk_13; // left alone when the stage is converted
}; // size = 0x14

// What FUN_00141d58 fills in and FUN_00157364 writes to the GPU. The class name is not known. One instruction each, so
// armlink's --inline put a NOP at every call of the constructor and the destructor (symbols/removed.csv).
struct Unk157364 {
    Unk157364();
    ~Unk157364();

    /* 0x00 */ Unk141D58Stage stages[COMBINER_STAGE_COUNT];
    /* 0x78 */ u32 unk_78;
}; // size = 0x7C

extern "C" {
void FUN_00141d58(Unk141D58Stage* stages, s32 count, Unk141D58Src* src); // 0x141D58
void FUN_00157364(void* model, Unk157364* stages);                       // 0x157364
}

#endif
