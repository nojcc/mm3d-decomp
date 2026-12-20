// The class whose vtable address point is 0x63B8E4 (header at 0x63B8DC): slot 0 is 0x5DEC74 and slot 3 0x60FB24.
// Slot 2 (0x5DEC3C) adds its two rates, scaled by the step it is given in milliseconds, to the pair at +0x94 of the
// object it is given and returns 1. No assert string names it.
#ifndef MM3D_CLASS_0063B8E4_H
#define MM3D_CLASS_0063B8E4_H

#include "global.h"

// What Unk63B8E4's slot 2 steps, as far as it uses it.
struct Unk63B8E4Target {
    /* 0x00 */ char unk_00[0x94];
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ f32 unk_98;
};

struct Unk63B8E4 {
    virtual void vfunc_00();                                  // [0] 0x5DEC74
    virtual void vfunc_04();                                  // [1] 0
    virtual s32 vfunc_08(f32* step, Unk63B8E4Target* target); // [2] 0x5DEC3C

    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
};

#endif
