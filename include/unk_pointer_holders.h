// Four globals that each hold a pointer to a word: three to D_006A4088 and one to D_006B091C. The game constructs them
// among its static initializers (0x61A290, 0x61A2BC, 0x61A940 and 0x61AD9C).
#ifndef MM3D_UNK_POINTER_HOLDERS_H
#define MM3D_UNK_POINTER_HOLDERS_H

#include "global.h"

struct Unk006A40A0 {
    Unk006A40A0(u32* p) : unk_0(p) {
    }

    /* 0x0 */ u32* unk_0;
};

struct Unk006A40B8 {
    Unk006A40B8(u32* p) : unk_0(p) {
    }

    /* 0x0 */ u32* unk_0;
};

struct Unk006B0914 {
    Unk006B0914(u32* p) : unk_0(p) {
    }

    /* 0x0 */ u32* unk_0;
};

struct Unk006B0918 {
    Unk006B0918(u32* p) : unk_0(p) {
    }

    /* 0x0 */ u32* unk_0;
};

extern "C" {
extern u32 D_006A4088;
extern u32 D_006B091C;
extern Unk006A40A0 D_006A40A0;
extern Unk006A40B8 D_006A40B8;
extern Unk006B0914 D_006B0914;
extern Unk006B0918 D_006B0918;
}

#endif
