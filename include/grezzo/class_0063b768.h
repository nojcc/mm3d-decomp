// The classes whose vtable address points are 0x63B768 (header at 0x63B760) and 0x63B9FC (header at 0x63B9F4): two
// that share their first nine slots (0x5DC70C, 0x5DCA40, 0x5DC88C, ..., 0x5DCB24, 0x60F008, 0x5DC810), so a common
// base. Slot 8 resets two floats and slot 7 tests a frame against an end. No assert string names them.
#ifndef MM3D_CLASS_0063B768_H
#define MM3D_CLASS_0063B768_H

#include "global.h"

struct Unk63B768Base {
    s32 FUN_0060f008();  // [7] 0x60F008: unk_29 set, or frame non-zero and not past end
    void FUN_005dc810(); // [8] 0x5DC810: unk_14 to 1, end to 0

    /* 0x00 */ void* vtable;
    /* 0x04 */ char unk_04[0x10];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ char unk_18[0x4];
    /* 0x1C */ f32 end;
    /* 0x20 */ f32 frame;
    /* 0x24 */ char unk_24[0x5];
    /* 0x29 */ u8 unk_29;
};

struct Unk63B768Target {
    virtual void vfunc_00(void* arg) = 0;
};

struct Unk63B768 : Unk63B768Base {
    void FUN_005dcd40(); // [5] 0x5DCD40: the target's slot 0 with unk_950

    /* 0x02C */ char unk_02C[0x924];
    /* 0x950 */ void* unk_950;
    /* 0x954 */ Unk63B768Target* unk_954;
};

#endif
