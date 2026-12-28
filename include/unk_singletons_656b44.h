// Four of the classes whose one object src/game/unsorted/singletons_656b44.cpp builds on first use. No assert string
// names them: two have the address of their vtable, two of their object.
#ifndef MM3D_UNK_SINGLETONS_656B44_H
#define MM3D_UNK_SINGLETONS_656B44_H

#include "types.h"

// The object at 0x7275A8.
struct Unk63A390 {
    struct Entry {
        /* 0x0 */ u32 unk_0; // 0 at first
        /* 0x4 */ u8 unk_4;  // 3 at first
        /* 0x5 */ char unk_5[0x3];
    }; // size = 0x8

    Unk63A390();  // 0x120780
    ~Unk63A390(); // 0x1207C8

    /* 0x00 */ void* vtable; // 0x63A390
    /* 0x04 */ Entry unk_04[22];
}; // size = 0xB4

// The object at 0x72765C.
struct Unk72765C {
    Unk72765C(); // 0x124CD8

    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ char unk_10[0x20];
}; // size = 0x30

// The object at 0x72768C.
struct Unk63A044 {
    Unk63A044();  // 0x11F798
    ~Unk63A044(); // 0x11F7E4

    /* 0x000 */ void* vtable; // 0x63A044
    /* 0x004 */ char unk_004[0x2DE];
    /* 0x2E2 */ u8 unk_2E2; // FUN_00126dbc tests it
    /* 0x2E3 */ char unk_2E3[0x1];
}; // size = 0x2E4

// The object at 0x727970.
struct Unk727970 {
    Unk727970();  // 0x161040
    ~Unk727970(); // 0x161094

    /* 0x000 */ void* unk_000; // freed by the destructor
    /* 0x004 */ char unk_004[0x834];
}; // size = 0x838

#endif
