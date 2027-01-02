// The constant tables from 0x630898: names of the graphics library, each found by its place in the table.
#ifndef MM3D_UNK_630898_H
#define MM3D_UNK_630898_H

#include "global.h"

typedef struct Unk630898Words4 {
    /* 0x0 */ u32 values[4];
} Unk630898Words4;

typedef struct Unk630898Words6 {
    /* 0x0 */ u32 values[6];
} Unk630898Words6;

typedef struct Unk630898Words8 {
    /* 0x0 */ u32 values[8];
} Unk630898Words8;

typedef struct Unk630898Words10 {
    /* 0x0 */ u32 values[10];
} Unk630898Words10;

typedef struct Unk630898Words14 {
    /* 0x0 */ u32 values[14];
} Unk630898Words14;

typedef struct Unk630898Words16 {
    /* 0x0 */ u32 values[16];
} Unk630898Words16;

typedef struct Unk630898Halves6 {
    /* 0x0 */ u16 values[6];
} Unk630898Halves6;

typedef struct Unk630898Halves8 {
    /* 0x0 */ u16 values[8];
} Unk630898Halves8;

typedef struct Unk630898 {
    /* 0x000 */ char unk_000[0x58];
    /* 0x058 */ Unk630898Words16 unk_058;
    /* 0x098 */ char unk_098[0x38];
    /* 0x0D0 */ Unk630898Words8 unk_0D0;
    /* 0x0F0 */ Unk630898Words6 unk_0F0;
    /* 0x108 */ Unk630898Words4 unk_108;
    /* 0x118 */ char unk_118[0x4C];
    /* 0x164 */ Unk630898Halves6 unk_164;
    /* 0x170 */ Unk630898Halves8 unk_170;
    /* 0x180 */ Unk630898Halves8 unk_180;
} Unk630898;

#ifdef __cplusplus
extern "C" {
#endif

extern const Unk630898 D_00630898;
extern const Unk630898Words10 D_006308A0; // the table at +0x8
extern const Unk630898Words10 D_006308C8; // the table at +0x30
extern const Unk630898Words14 D_00630930; // the table at +0x98

#ifdef __cplusplus
}
#endif

#endif
