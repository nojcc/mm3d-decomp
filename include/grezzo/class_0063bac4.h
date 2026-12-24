// The class whose vtable address point is 0x63BAC4 (header at 0x63BABC). Its one virtual keeps the block of data it is
// given at unk_04, as Unk63BAAC's (include/grezzo/class_0063baac.h) does. No assert string names it.
#ifndef MM3D_CLASS_0063BAC4_H
#define MM3D_CLASS_0063BAC4_H

#include "global.h"

struct Unk63BAC4 {
    Unk63BAC4();                       // 0x131754: unk_04 to NULL, unk_08 to 1
    virtual void vfunc_00(void* data); // [0] 0x5E272C

    /* 0x04 */ void* unk_04;
    /* 0x08 */ u8 unk_08;
}; // size = 0xC (at least)

#endif
