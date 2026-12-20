// The class whose vtable address point is 0x63ACDC (header at 0x63ACD4): slots 0 to 2 are 0; slot 3 (0x5C600C) seeks
// the file at +4, slot 9 (0x60AEF0) gives its size, each passing a failure to FUN_00192e1c with the pc, and slot 10
// (0x13C17C) reads through it. No assert string names it.
#ifndef MM3D_CLASS_0063ACDC_H
#define MM3D_CLASS_0063ACDC_H

#include "global.h"

extern "C" {
// Sends result and pc in the request at 0x7B2940 (0xD798) through 0x121BFC: a fatal error report.
void FUN_00192e1c(s32 result, u32 pc); // 0x192E1C
}

// A failed result (bit 31 set) goes to FUN_00192e1c with the caller's pc, taken before the test.
inline void Unk63ACDC_FatalIfFailed(s32 result, u32 pc) {
    if (result & 0x80000000) {
        FUN_00192e1c(result, pc);
    }
}

// A file read in pieces through FUN_00120e14 from a 64-bit position at +4, which each piece advances. The position is
// only 4-aligned (the file sits at +4 of Unk63ACDC), so it is two words here.
struct Unk13C184File {
    s32 Read(s32* bytesRead, void* buffer, u32 size); // 0x13C184: 0, or FUN_00120e14's error
    s32 Seek(s64 offset, s32 base);                   // 0x17A738: base 0 from the start, 1 from here, 2 from the end
    s32 GetSize(s64* size);                           // 0x126DD4: through 0x161F78, kept at +0xC

    /* 0x00 */ u32 handle;
    /* 0x04 */ u32 positionLo;
    /* 0x08 */ s32 positionHi;
    /* 0x0C */ u32 sizeLo;
    /* 0x10 */ s32 sizeHi;
};

struct Unk63ACDC {
    virtual ~Unk63ACDC();                                         // [0] 0, [1] 0
    virtual void vfunc_08();                                      // [2] 0
    virtual void vfunc_0C(s64 offset, s32 base);                  // [3] 0x5C600C: the file's Seek
    virtual void vfunc_10();                                      // [4] 0
    virtual void vfunc_14();                                      // [5] 0
    virtual void vfunc_18();                                      // [6] 0
    virtual void vfunc_1C();                                      // [7] 0
    virtual void vfunc_20();                                      // [8] 0
    virtual s64 vfunc_24();                                       // [9] 0x60AEF0: the file's size
    virtual s32 vfunc_28(s32* bytesRead, void* buffer, u32 size); // [10] 0x13C17C: the file's Read

    /* 0x04 */ Unk13C184File file;
};

#endif
