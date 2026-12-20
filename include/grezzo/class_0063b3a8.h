// Two classes whose vtables (address points 0x63B3A8 and 0x63B3BC) have three slots: slot 0 (0x5D54E8 and 0x5D54EC),
// 0 and slot 2 (0x60C0E4 and 0x60C138), which scales t by the last index of a table of 10-byte entries (D_00631334, 97
// of them, and D_00630ED4, 112), clamps it into the table and copies that entry out. Three more (0x63B430, 0x63B480 and
// 0x63B494) do the same in slot 2 (0x60C7C0, 0x60CA48 and 0x60CAAC) with the eased (2 - t) * t (D_006316FE, 122
// entries, D_00631BC2, 93, and D_00631F64, 93). No assert string names them.
#ifndef MM3D_CLASS_0063B3A8_H
#define MM3D_CLASS_0063B3A8_H

#include "global.h"

// 10 bytes with no alignment: armcc copies one with two unaligned word loads and a halfword.
struct Unk63B3A8Entry {
    /* 0x0 */ u8 data[10];
};

extern const Unk63B3A8Entry D_00631334[97];  // Unk63B3A8's
extern const Unk63B3A8Entry D_00630ED4[112]; // Unk63B3BC's
extern const Unk63B3A8Entry D_006316FE[122]; // Unk63B430's
extern const Unk63B3A8Entry D_00631BC2[93];  // Unk63B480's
extern const Unk63B3A8Entry D_00631F64[93];  // Unk63B494's

struct Unk63B3A8 {
    virtual void vfunc_00();                                     // [0] 0x5D54E8
    virtual void vfunc_04();                                     // [1] 0
    virtual void vfunc_08(s32 arg1, Unk63B3A8Entry* out, f32 t); // [2] 0x60C0E4
};

struct Unk63B3BC {
    virtual void vfunc_00();                                     // [0] 0x5D54EC
    virtual void vfunc_04();                                     // [1] 0
    virtual void vfunc_08(s32 arg1, Unk63B3A8Entry* out, f32 t); // [2] 0x60C138
};

struct Unk63B430 {
    virtual void vfunc_00();                                     // [0] 0x5D5718
    virtual void vfunc_04();                                     // [1] 0
    virtual void vfunc_08(s32 arg1, Unk63B3A8Entry* out, f32 t); // [2] 0x60C7C0
};

struct Unk63B480 {
    virtual void vfunc_00();                                     // [0] 0x5D59B4
    virtual void vfunc_04();                                     // [1] 0
    virtual void vfunc_08(s32 arg1, Unk63B3A8Entry* out, f32 t); // [2] 0x60CA48
};

struct Unk63B494 {
    virtual void vfunc_00();                                     // [0] 0x5D59B8
    virtual void vfunc_04();                                     // [1] 0
    virtual void vfunc_08(s32 arg1, Unk63B3A8Entry* out, f32 t); // [2] 0x60CAAC
};

#endif
