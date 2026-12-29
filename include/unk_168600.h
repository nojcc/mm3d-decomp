// The first of the two loaders FUN_0014ed64 makes: a draw list with its description's block, three animated parts and
// up to four models. No assert string names it, so the names are placeholders.
#ifndef MM3D_UNK_168600_H
#define MM3D_UNK_168600_H

#include "global.h"
#include "grezzo/class_0063c740.h"
#include "unk_17e3c4.h"
#include "unk_79cec0.h"

struct Unk168600Entry {
    /* 0x0 */ Unk17E3C4* unk_0;
    /* 0x4 */ s32 id;
}; // size = 0x8

// FUN_001682a8 fills it in from the archive of an object.
struct Unk168600 {
    /* 0x00 */ void* unk_00; // a block FUN_001b6574 takes back
    /* 0x04 */ Unk79CEC0* unk_04;
    /* 0x08 */ s32 count;
    /* 0x0C */ ZARInfo* zarInfo;
    /* 0x10 */ void* cmb;
    /* 0x14 */ Unk1F202C* unk_14[3];
    /* 0x20 */ Unk168600Entry entries[4]; // FUN_00168400 adds one for each new id
}; // size = 0x40

extern "C" void FUN_00168520(Unk168600* self); // 0x168520: frees what it holds

extern "C" {
void* FUN_00167030(u32 heap, Unk79CEC0* list, s32 arg2, s32 arg3); // 0x167030
void FUN_0020af3c(void* self, const f32* values);                  // 0x20AF3C: copies twelve floats to +0x2CC
extern const f32 D_006502C4[];                                     // FUN_001682a8 hands it to FUN_0020af3c
extern const s32 D_006502F4[3];                                    // the indices of its textures
}

#endif
