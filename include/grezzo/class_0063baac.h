// The class whose vtable address point is 0x63BAAC (header at 0x63BAA4). No assert string names it;
// ObjectBankArchive.cpp is an unreliable attribution of its constructor (0x131728), which clears the fields below. Its
// one virtual (0x5E25E0) takes a block of data: unless unk_08 is set, it keeps the block at unk_04 and offsets into it
// (+0x18, +0x1C).
#ifndef MM3D_CLASS_0063BAAC_H
#define MM3D_CLASS_0063BAAC_H

#include "global.h"

struct Unk63BAAC {
    Unk63BAAC();                       // 0x131728
    virtual void vfunc_00(void* data); // [0] 0x5E25E0

    /* 0x04 */ void* unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x0C */ void* unk_0C;
    /* 0x10 */ void* unk_10;
    /* 0x14 */ void* unk_14;
    /* 0x18 */ void* unk_18;
}; // size = 0x1C (at least)

#endif
