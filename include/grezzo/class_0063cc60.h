// The class whose vtable address point is 0x63CC60 (header at 0x63CC58): an empty destructor (0x6020F8), then
// Unk63BA50's first two slots (0x5E15A0 and 0x5E15CC) and its own slot 4 (0x6020CC), which has their code: each passes
// its two arguments to FUN_004cdf24 with flag 0 and maps the result. No assert string names it.
#ifndef MM3D_CLASS_0063CC60_H
#define MM3D_CLASS_0063CC60_H

#include "global.h"
#include "grezzo/class_0063ba50.h" // FUN_004cdf24

struct Unk63CC60 {
    virtual ~Unk63CC60();                         // [0] 0x6020F8, [1] 0
    virtual s32 vfunc_08(s32 arg0, s32 arg1);     // [2] 0x5E15A0
    virtual s32 vfunc_0C(s32 arg0, s32 arg1);     // [3] 0x5E15CC
    virtual s32 FUN_006020cc(s32 arg0, s32 arg1); // [4] 0x6020CC
};

#endif
