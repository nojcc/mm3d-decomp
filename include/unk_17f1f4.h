// Unk17F1F4: three parts, each a 0x10-byte head and a 0x59C-byte Unk1D7194, then a CMB, its model, one more
// Unk1D7194 and the pointers to what FUN_001971d8 blends. Unk1971D8 (include/unk_198690.h) holds two.
#ifndef MM3D_UNK_17F1F4_H
#define MM3D_UNK_17F1F4_H

#include "types.h"
#include "color.h"
#include "z3Dmath.h"

// The four elements of a model: constructor 0x1330E4.
struct Unk1330E4 {
    Unk1330E4();
    ~Unk1330E4();

    /* 0x000 */ char unk_000[0x118];
}; // size = 0x118

// Constructor 0x132A2C (vtable 0x63BE78).
struct Unk132A2C {
    Unk132A2C();

    /* 0x0 */ void* vtable;
    /* 0x4 */ u8 unk_4[0x8];
}; // size = 0xC

// Constructor 0x125C30.
struct Unk125C30 {
    Unk125C30();

    /* 0x00 */ char unk_00[0x1C];
}; // size = 0x1C

// A colour of four bytes that starts clear.
struct Unk1D7194Color {
    Unk1D7194Color() {
        r = g = b = a = 0;
    }

    u8 r, g, b, a;
};

extern "C" const Color_RGBAf D_00627A2C;

// The object ModelMaterial (include/z3Dactor.h) shows the first 0x570 bytes of.
struct Unk1D7194 {
    Unk1D7194();  // 0x1D7194
    ~Unk1D7194(); // 0x1D7400

    /* 0x000 */ void* unk_000;
    /* 0x004 */ u8 unk_004;
    /* 0x005 */ u8 unk_005;
    /* 0x006 */ u8 unk_006;
    /* 0x007 */ u8 unk_007;
    /* 0x008 */ Color_RGBAf unk_008[6];
    /* 0x068 */ u32 unk_068;
    /* 0x06C */ u8 unk_06C;
    /* 0x06D */ u8 unk_06D;
    /* 0x06E */ u8 unk_06E;
    /* 0x06F */ u8 unk_06F;
    /* 0x070 */ Unk1330E4 unk_070[4];
    /* 0x4D0 */ Color_RGBAf unk_4D0;
    /* 0x4E0 */ Unk1D7194Color unk_4E0;
    /* 0x4E4 */ u32 unk_4E4;
    /* 0x4E8 */ f32 unk_4E8;
    /* 0x4EC */ f32 unk_4EC;
    /* 0x4F0 */ u8 unk_4F0;
    /* 0x4F1 */ u8 unk_4F1;
    /* 0x4F2 */ u8 unk_4F2;
    /* 0x4F3 */ u8 unk_4F3;
    /* 0x4F4 */ u8 unk_4F4;
    /* 0x4F5 */ u8 unk_4F5;
    /* 0x4F6 */ u8 unk_4F6;
    /* 0x4F7 */ u8 unk_4F7;
    /* 0x4F8 */ u8 unk_4F8;
    /* 0x4F9 */ u8 unk_4F9;
    /* 0x4FA */ u8 unk_4FA;
    /* 0x4FC */ u32 unk_4FC;
    /* 0x500 */ Mtx44 unk_500;
    /* 0x540 */ MtxF unk_540;
    /* 0x570 */ u16 unk_570;
    /* 0x574 */ Unk132A2C unk_574;
    /* 0x580 */ Unk125C30 unk_580;
}; // size = 0x59C

struct Unk196C44 {
    Unk196C44();  // 0x196C44
    ~Unk196C44(); // 0x196C58

    /* 0x000 */ void* cmbs[2]; // ZARInfo_GetCMBByIndex's (0x19713C), which FUN_001996cc is given (0x197410)
    /* 0x008 */ struct Model* models[2];
    /* 0x010 */ Unk1D7194 unk_010;
    /* 0x5AC */ u32 unk_5AC[2];   // what each buffer holds: floats if it is 0x1406, else bytes (0x197348)
    /* 0x5B4 */ s32 unk_5B4[2];   // each buffer's size in bytes
    /* 0x5BC */ void* unk_5BC[2]; // the buffers FUN_001971d8 blends into, from the heap D_0072F7F0
}; // size = 0x5C4

struct Unk17F1F4 {
    Unk17F1F4();  // 0x17F1F4
    ~Unk17F1F4(); // 0x17F228

    /* 0x0000 */ Unk196C44 unk_0000[3];
    /* 0x114C */ void* cmb; // ZARInfo_GetCMBByIndex's (0x17F18C)
    /* 0x1150 */ struct Model* model;
    /* 0x1154 */ Unk1D7194 unk_1154;
    /* 0x16F0 */ char unk_16F0[0x9C0]; // the pointers FUN_0017ef04 stores for FUN_001971d8 to blend (0x17F000)
    /* 0x20B0 */ u8 unk_20B0;          // FUN_0017ef04 takes both from its table (0x17EF48)
    /* 0x20B1 */ u8 unk_20B1;
}; // size = 0x20B4

#endif
