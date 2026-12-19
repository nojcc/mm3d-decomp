// The class whose vtable address point is 0x63B1DC (header at 0x63B1D4): a stream over a buffer in memory. No assert
// string names it. Slot 0 (0x5D1DF4) clears buffer, size and pos; slots 3, 4 and 6 are 0 (--vfe). The class at
// 0x63B1C8 (one slot, Read) reads the same three fields.
#ifndef MM3D_CLASS_0063B1DC_H
#define MM3D_CLASS_0063B1DC_H

#include "global.h"

struct Unk63B1DC {
    virtual void FUN_005d1df4();               // [0] 0x5D1DF4: clears buffer, size and pos
    virtual u32 FUN_0060b9fc();                // [1] 0x60B9FC: returns size
    virtual void Seek(s32 offset, s32 origin); // [2] 0x5D1DC4: from the start, pos or end (0, 1, 2)

    /* 0x04 */ char unk_04[0x10];
    /* 0x14 */ u8* buffer;
    /* 0x18 */ u32 size;
    /* 0x1C */ u32 pos;
};

// The class whose vtable address point is 0x63B1C8 (header at 0x63B1C0): reads from the same fields.
struct Unk63B1C8 {
    virtual u32 Read(void* dst, u32 len); // [0] 0x5D1D8C: copies up to len bytes from pos; pos stays

    /* 0x04 */ char unk_04[0x10];
    /* 0x14 */ u8* buffer;
    /* 0x18 */ u32 size;
    /* 0x1C */ u32 pos;
};

#endif
