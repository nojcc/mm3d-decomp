// An object with a range of frames that may wrap around its length, such as D_007C90A8.
#ifndef MM3D_UNK_1D93D0_H
#define MM3D_UNK_1D93D0_H

#include "global.h"

struct Unk1D93D0Range {
    /* 0x0 */ s32 start;
    /* 0x4 */ s32 end;
    /* 0x8 */ s32 count;
};

struct Unk1D93D0 {
    /* 0x0 */ s32 unk_0;
    /* 0x4 */ s32 length;
    /* 0x8 */ Unk1D93D0Range* range;
};

extern "C" {
s32 FUN_001d93d0(Unk1D93D0* self, s32 frame); // 0x1D93D0: whether frame is in the range
s32 FUN_001d9424(Unk1D93D0* self);            // 0x1D9424: the range's count
}

#endif
