// The class whose vtable address point is 0x63BC88 (header at 0x63BC80): slot 0 is 0x5E80C0 (it takes an argument, so
// it is not a destructor), slot 1 is 0 and slot 2 is 0x140DF8. No assert string names it.
#ifndef MM3D_CLASS_0063BC88_H
#define MM3D_CLASS_0063BC88_H

#include "global.h"

struct Unk63BC88 {
    virtual void vfunc_00(void* arg); // [0] 0x5E80C0
    virtual void vfunc_04();          // [1] 0
    virtual void vfunc_08();          // [2] 0x140DF8: FUN_00140e10 with D_006A3A48.unk_08 and unk_D0

    /* 0x04 */ char unk_04[0xCC];
    /* 0x0D0 */ char unk_D0[0x4]; // what FUN_00140e10 hands to FUN_00156acc
};

extern "C" {
uint32_t FUN_00140640(void);                // 0x140640: D_006A3A48.unk_08 (src/game/unsorted/global_word_loads.cpp)
void FUN_00140e10(uint32_t obj, void* arg); // 0x140E10
}

#endif
