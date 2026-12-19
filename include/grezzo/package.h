// The class whose vtable address point is 0x63AB4C, in Package.cpp (src/game/grezzo/package.cpp has the evidence for
// the file). Slot 2 passes its arguments on to FUN_005c5a30 with one of its two members at 0x1C and 0x30. Nothing names
// the class itself.
#ifndef MM3D_PACKAGE_H
#define MM3D_PACKAGE_H

#include "global.h"

struct Unk63AB4CSub {
    /* 0x00 */ char unk_00[0x14];
}; // size = 0x14

struct Unk63AB4CHeader {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ u16 count;
};

struct Unk63AB4C {
    void FUN_005c5bcc(s32 a1, Unk63AB4CHeader* header, u16 id); // [0] 0x5C5BCC: allocates count entries, cleared
    // 0x5C5A30. It reads its last argument from the stack as a float; declared s32 here, as a hard-float f32
    // parameter would go in s0.
    void FUN_005c5a30(Unk63AB4CSub* sub, s32 a1, s32 a2, s32 a3, s32 a5);
    void FUN_005c5b88(s32 a1, s32 a2, s32 a3, s32 alt, s32 a5); // [2] 0x5C5B88

    /* 0x00 */ void* vtable;
    /* 0x04 */ char unk_04[0x6];
    /* 0x0A */ u16 id;
    /* 0x0C */ char unk_0C[0x10];
    /* 0x1C */ Unk63AB4CSub unk_1C;
    /* 0x30 */ Unk63AB4CSub unk_30;
    /* 0x44 */ char unk_44[0x14];
    /* 0x58 */ s32 count;
    /* 0x5C */ void** entries; // slot 0 allocates count of them from heap, recording Package.cpp:558
    /* 0x60 */ void* heap;
};

#endif
