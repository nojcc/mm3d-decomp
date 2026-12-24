// The class whose vtable address point is 0x63B520 (header at 0x63B518), a vtable of the destructor alone (the deleting
// destructor is 0, --vfe). No assert string names it.
#ifndef MM3D_CLASS_0063B520_H
#define MM3D_CLASS_0063B520_H

#include "global.h"

// What the class keeps a list of at +0x130, linked through +0x1AC.
struct Unk63B520Node {
    void FUN_001d6f38(); // 0x1D6F38

    /* 0x000 */ char unk_000[0x94];
    /* 0x094 */ char unk_094[0xA0]; // what FUN_005d43b4 sets a decay rate in; its first byte is 4 once stopped
    /* 0x134 */ u8 unk_134;
    /* 0x135 */ u8 unk_135;
    /* 0x136 */ char unk_136[0x2];
    /* 0x138 */ u8 unk_138; // set: FUN_001d6f38 leaves unk_1A8 alone
    /* 0x139 */ char unk_139[0x67];
    /* 0x1A0 */ void* unk_1A0; // cleared with unk_1A4 by FUN_001d6f20
    /* 0x1A4 */ void* unk_1A4;
    /* 0x1A8 */ void* unk_1A8;
    /* 0x1AC */ Unk63B520Node* next;
};

// A free function, not a method: it tests the node for NULL, which armcc drops from a method's `this`.
extern "C" void FUN_001d6f20(Unk63B520Node* node); // 0x1D6F20

struct Unk63B520 {
    // [0] 0x5D81C0, [1] 0: calls 0x1D6AEC, then 0x1D6F38 on each node whose byte at +0x135 is set and 0x1D6F20 on
    // each node, and clears the list and the byte at +5
    virtual ~Unk63B520();
    void FUN_001d6aec(); // 0x1D6AEC

    /* 0x004 */ u8 unk_004;
    /* 0x005 */ u8 unk_005;
    /* 0x006 */ char unk_006[0x126];
    /* 0x12C */ void* unk_12C; // set by Unk63B6C0::Create for the derived Unk63B5E0
    /* 0x130 */ Unk63B520Node* nodes;
};

#endif
