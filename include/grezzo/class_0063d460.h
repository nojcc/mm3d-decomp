// The class whose vtable address point is 0x63D460 (header at 0x63D458). Its vtable has only the two destructor slots.
// The class at 0x63D224 keeps one at +8, which FUN_001454b8 clears. No assert string names it.
#ifndef MM3D_CLASS_0063D460_H
#define MM3D_CLASS_0063D460_H

#include "global.h"

struct Unk63D460 {
    Unk63D460();          // 0x1353E8
    virtual ~Unk63D460(); // [0] 0x145564: clears the four words, as FUN_0014554c does; [1] 0

    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
}; // size = 0x14

#endif
