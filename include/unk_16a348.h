// A header of 12-byte entries found by their type, and what FUN_00155758 and FUN_001556b0 keep with it. No assert
// string names either.
#ifndef MM3D_UNK_16A348_H
#define MM3D_UNK_16A348_H

#include "types.h"

typedef struct Unk16A348Entry {
    /* 0x0 */ u16 type;
    /* 0x2 */ char unk_2[0x2];
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
} Unk16A348Entry; // size = 0xC

#ifdef __cplusplus
template <s32 COUNT> struct Unk16A348 {
    // Always inlined, so the game has no copy of it. All seven functions in entry_by_type.cpp need it: each is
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

struct Unk1667E4 {
    /* 0x00 */ Unk16A348<3> unk_00;
    /* 0x38 */ void* unk_38; // FUN_001667f0 sets it, 8 bytes into the data it is given
    /* 0x3C */ void* unk_3C; // the same for FUN_001667e4
    /* 0x40 */ char unk_40[0x4];
}; // size = 0x44

extern "C" {
u32 FUN_0016a348(Unk16A348<3>* self);           // 0x16A348: unk_4 of the entry of type 0x2001
u32 FUN_0015a94c(Unk16A348<3>* self);           // 0x15A94C: its unk_8
u32 FUN_0016a388(Unk16A348<3>* self);           // 0x16A388: unk_8 of the entry of type 0x2000
u32 FUN_0016a3c0(Unk16A348<3>* self);           // 0x16A3C0: its unk_4
void FUN_001667e4(Unk1667E4* self, void* data); // 0x1667E4
void FUN_001667f0(Unk1667E4* self, void* data); // 0x1667F0
}
#endif

#endif
