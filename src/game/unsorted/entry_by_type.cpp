/* armcc 5.04 b82 matched TU. */
/* Look up the first of an object's 12-byte entries from +0x14 with a type, and return its word at +4 (+8 in
 * FUN_0015a94c; FUN_00198dac adds it to the object's address). FUN_0016a388 (entry_type_2000.cpp) is the same for
 * 0x2000. With none, the game reads through NULL. Written from the game's code. */
#include "global.h"

typedef struct Unk16A348Entry {
    /* 0x0 */ u16 type;
    /* 0x2 */ char unk_2[0x2];
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
} Unk16A348Entry; // size = 0xC

template <s32 COUNT> struct Unk16A348 {
    // Always inlined, so the game has no copy of it. All seven functions here need it: each is
    // 9 words off or more with the loop written out in it.
    Unk16A348Entry* Find(u16 type) {
        for (s32 i = 0; i < COUNT; i++) {
            if (entries[i].type == type) {
                return &entries[i];
            }
        }
        return NULL;
    }

    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ Unk16A348Entry entries[COUNT];
};

extern "C" {

u32 FUN_0016a348(void* self) {
    Unk16A348Entry* entry = ((Unk16A348<3>*)self)->Find(0x2001);

    return entry->unk_4;
}

u32 FUN_001804e0(void* self) {
    Unk16A348Entry* entry = ((Unk16A348<3>*)self)->Find(0x2002);

    return entry->unk_4;
}

u32 FUN_0060c1c4(void* self) {
    Unk16A348Entry* entry = ((Unk16A348<3>*)self)->Find(0x4002);

    return entry->unk_4;
}

u32 FUN_0060c23c(void* self) {
    Unk16A348Entry* entry = ((Unk16A348<3>*)self)->Find(0x4001);

    return entry->unk_4;
}

u32 FUN_001bd474(void* self) {
    Unk16A348Entry* entry = ((Unk16A348<2>*)self)->Find(0x6801);

    return entry->unk_4;
}

void* FUN_00198dac(void* self) {
    Unk16A348Entry* entry = ((Unk16A348<2>*)self)->Find(0x6801);

    return (u8*)self + entry->unk_4;
}

u32 FUN_0015a94c(void* self) {
    Unk16A348Entry* entry = ((Unk16A348<3>*)self)->Find(0x2001);

    return entry->unk_8;
}
}
