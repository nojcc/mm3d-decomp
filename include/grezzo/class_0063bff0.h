// The class whose vtable address point is 0x63BFF0 (a sibling of 0x63C030 over the same base). Slot 4 places its
// vector by the matrix it is given, as the mode at 0x114 says. No assert string names it.
#ifndef MM3D_CLASS_0063BFF0_H
#define MM3D_CLASS_0063BFF0_H

#include "global.h"

struct Unk63BFF0 {
    void FUN_005ed96c(MtxF* mtx); // [4] 0x5ED96C

    /* 0x000 */ void* vtable;
    /* 0x004 */ char unk_004[0x74];
    /* 0x078 */ Vec3f unk_078;
    /* 0x084 */ Vec3f unk_084;
    /* 0x090 */ char unk_090[0xC];
    /* 0x09C */ Vec3f unk_09C;
    /* 0x0A8 */ Vec3f unk_0A8;
    /* 0x0B4 */ char unk_0B4[0x60];
    /* 0x114 */ u8 mode;
};

#endif
