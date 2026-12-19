// The class whose vtable address point is 0x63BA50 (header at 0x63BA48), three slots that each pass their two
// arguments to FUN_004cdf24 with a flag and map its result: 0x10000 to 0x1010000, anything else with bit 25 set. The
// code at 0x108E78 refers to it. No assert string names it.
#ifndef MM3D_CLASS_0063BA50_H
#define MM3D_CLASS_0063BA50_H

#include "global.h"

extern "C" {
// Switches on its first argument (0x100 to 0x105); unread.
s32 FUN_004cdf24(s32 arg0, s32 arg1, s32 arg2); // 0x4CDF24
}

struct Unk63BA50 {
    s32 FUN_005e15a0(s32 arg0, s32 arg1); // [0] 0x5E15A0: flag 0
    s32 FUN_005e15cc(s32 arg0, s32 arg1); // [1] 0x5E15CC: flag 0, byte-identical to slot 0
    s32 FUN_005e1574(s32 arg0, s32 arg1); // [2] 0x5E1574: flag 1

    /* 0x00 */ void* vtable;
};

#endif
