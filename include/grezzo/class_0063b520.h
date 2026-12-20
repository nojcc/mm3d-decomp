// The class whose vtable address point is 0x63B520 (header at 0x63B518), a vtable of the destructor alone (the deleting
// destructor is 0, --vfe). No assert string names it.
#ifndef MM3D_CLASS_0063B520_H
#define MM3D_CLASS_0063B520_H

#include "global.h"

// What the class keeps a list of at +0x130, linked through +0x1AC.
struct Unk63B520Node {
    void FUN_001d6f20(); // 0x1D6F20
    void FUN_001d6f38(); // 0x1D6F38

    /* 0x000 */ char unk_000[0x135];
    /* 0x135 */ u8 unk_135;
    /* 0x136 */ char unk_136[0x76];
    /* 0x1AC */ Unk63B520Node* next;
};

struct Unk63B520 {
    // [0] 0x5D81C0, [1] 0: calls 0x1D6AEC, then 0x1D6F38 on each node whose byte at +0x135 is set and 0x1D6F20 on
    // each node, and clears the list and the byte at +5
    virtual ~Unk63B520();
    void FUN_001d6aec(); // 0x1D6AEC

    /* 0x004 */ u8 unk_004;
    /* 0x005 */ u8 unk_005;
    /* 0x006 */ char unk_006[0x12A];
    /* 0x130 */ Unk63B520Node* nodes;
};

#endif
