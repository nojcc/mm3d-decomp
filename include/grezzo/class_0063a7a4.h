// The class whose vtable address point is 0x63A7A4 (header at 0x63A79C). No assert string names it. An object of
// just its vtable, which 0x16B670 builds with memory from D_006A40CC.unk_04: its slots 0 and 1 pass on to that
// table's two functions, which 0x16B670 uses to get memory (unk_04) and give it back (unk_08).
#ifndef MM3D_CLASS_0063A7A4_H
#define MM3D_CLASS_0063A7A4_H

#include "global.h"

// Two functions set together by 0x15BA8C and cleared together by 0x15BA74.
typedef struct Unk6A40CC {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ void* (*unk_04)(u32 size);
    /* 0x08 */ void (*unk_08)(void* ptr);
} Unk6A40CC;

extern Unk6A40CC D_006A40CC;

struct Unk63A7A4 {
    virtual void* vfunc_00(u32 size); // [0] 0x5BFA58
    virtual void vfunc_04(void* ptr); // [1] 0x5BFA38: nothing for NULL
    virtual void vfunc_08();          // [2] 0x5BFA54: empty
};

#endif
