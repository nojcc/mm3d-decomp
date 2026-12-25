// The class whose vtable address point is 0x63BC80 (header at 0x63BC78), which its constructor (0x1092CC) stores:
// slots 0, 1 and 3 are 0, slot 2 is 0x5E80C0 and slot 4 is 0x140DF8. No assert string names it.
#ifndef MM3D_CLASS_0063BC80_H
#define MM3D_CLASS_0063BC80_H

#include "global.h"

struct Unk114280 {
    Unk114280(); // 0x114280

    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ char unk_0D[0x87];
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ char unk_98[0x4];
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ u8 unk_A0;
    /* 0xA1 */ char unk_A1[0x3];
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ char unk_AC[0x10];
    /* 0xBC */ s32 unk_BC;
    /* 0xC0 */ char unk_C0[0xC];
}; // size = 0xCC

struct Unk12593C {
    Unk12593C(); // 0x12593C

    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ char unk_10[0x4];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18;
}; // size = 0x1C

struct Unk140E10;
struct Unk63BC80 {
    Unk63BC80();                      // 0x1092CC
    virtual void vfunc_00();          // [0] 0
    virtual void vfunc_04();          // [1] 0
    virtual void vfunc_08(void* arg); // [2] 0x5E80C0
    virtual void vfunc_0C();          // [3] 0
    virtual void vfunc_10();          // [4] 0x140DF8: FUN_00140e10 with D_006A3A48.unk_08 and unk_D0

    /* 0x04 */ Unk114280 unk_04;
    /* 0xD0 */ Unk12593C unk_D0; // what FUN_00140e10 hands to FUN_00156acc
    /* 0xEC */ s32 unk_EC;
    /* 0xF0 */ s32 unk_F0;
};

extern "C" {
struct Unk140E10* FUN_00140640(void); // 0x140640: D_006A3A48.unk_08 (src/game/unsorted/global_word_loads.cpp)
void FUN_00140e10(struct Unk140E10* self, Unk12593C* arg1); // 0x140E10
}

#endif
