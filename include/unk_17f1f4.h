// An object holding a model of 0x59C bytes three times, each after a 0x10-byte head, and once more at its end.
#ifndef MM3D_UNK_17F1F4_H
#define MM3D_UNK_17F1F4_H

#include "global.h"

struct Unk1D7194 {
    Unk1D7194();  // 0x1D7194
    ~Unk1D7194(); // 0x1D7400

    /* 0x000 */ char unk_000[0x59C];
}; // size = 0x59C

struct Unk196C44 {
    Unk196C44();  // 0x196C44
    ~Unk196C44(); // 0x196C58

    /* 0x000 */ char unk_000[0x10];
    /* 0x010 */ Unk1D7194 unk_010;
    /* 0x5AC */ char unk_5AC[0x18];
}; // size = 0x5C4

struct Unk17F1F4 {
    Unk17F1F4();  // 0x17F1F4
    ~Unk17F1F4(); // 0x17F228

    /* 0x0000 */ Unk196C44 unk_0000[3];
    /* 0x114C */ char unk_114C[0x8];
    /* 0x1154 */ Unk1D7194 unk_1154;
};

#endif
