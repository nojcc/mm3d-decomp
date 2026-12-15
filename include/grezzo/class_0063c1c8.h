// The class whose vtable address point is 0x63C1C8 (header at 0x63C1C0). No assert string names
// it. 0x5F3160 is slot 7. The destructor is not defined here, so this file does not emit the vtable.
#ifndef MM3D_CLASS_0063C1C8_H
#define MM3D_CLASS_0063C1C8_H

#include "global.h"

struct Unk63C1C8 {
    virtual ~Unk63C1C8();
    virtual void vfunc_1C(); // [7] 0x5F3160

    /* 0x04 */ char unk_04[0x16C];
    /* 0x170 */ void* unk_170;
    /* 0x174 */ void* unk_174;
    /* 0x178 */ void* unk_178;
};

extern "C" {
void* FUN_001598a0(void* layout, const char* name, s32 flag); // 0x1598A0
}

#endif
