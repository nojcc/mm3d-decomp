// The element class of the array at 0x79CEC0 (0x204 bytes each, built by FUN_00241c94 through FUN_00100394): a list of
// draw commands and the description it is made from. No assert string names the file and no zeldaret counterpart, so
// the names are placeholders.
#ifndef MM3D_UNK_79CEC0_H
#define MM3D_UNK_79CEC0_H

#include "global.h"

typedef struct Unk79CEC0Desc {
    /* 0x000 */ u32 unk_000[115];
} Unk79CEC0Desc; // size = 0x1CC

class Unk79CEC0 {
  public:
    Unk79CEC0();
    void FUN_001c449c();

    /* 0x000 */ Unk79CEC0Desc* unk_000; // the description in use: its own copy
    /* 0x004 */ Unk79CEC0Desc unk_004;
    /* 0x1D0 */ char unk_1D0[0x10];
    /* 0x1E0 */ void* unk_1E0;
    /* 0x1E4 */ void* unk_1E4;
    /* 0x1E8 */ void* unk_1E8;
    /* 0x1EC */ void* unk_1EC;
    /* 0x1F0 */ void* unk_1F0;
    /* 0x1F4 */ void* unk_1F4;
    /* 0x1F8 */ void* unk_1F8;
    /* 0x1FC */ void* unk_1FC;
    /* 0x200 */ char unk_200[0x4];
}; // size = 0x204

#endif
