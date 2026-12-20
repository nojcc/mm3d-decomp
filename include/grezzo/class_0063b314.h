// The class whose vtable address point is 0x63B314: a window onto a stream (start at 0x40, size at 0x44) with a seek
// that clamps to the window, and a release of a tagged handle. No assert string names it.
#ifndef MM3D_CLASS_0063B314_H
#define MM3D_CLASS_0063B314_H

#include "global.h"

extern "C" {
// Called when the handle's low bit is set; unread.
void FUN_001622ec(); // 0x1622EC
// Calls slot 12 of obj's vtable when obj is not NULL.
void FUN_001515dc(void* obj); // 0x1515DC
}

// A stream position: seeking from the start (0), the current position (1) or the end (2).
struct Unk5D0E64 {
    void FUN_005d0e64(s32 offset, s32 whence); // 0x5D0E64

    /* 0x00 */ s32 size;
    /* 0x04 */ s32 pos;
};

struct Unk63B314Handle {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u32 ptr; // an object pointer; bit 0 is a flag
};

struct Unk63B314 {
    void FUN_005d4d18();                       // [0] 0x5D4D18
    void FUN_005d4cb4(s32 offset, s32 whence); // [2] 0x5D4CB4
    s32 FUN_0060bb68();                        // [7] 0x60BB68: the position within the window

    /* 0x00 */ void* vtable;
    /* 0x04 */ char unk_04[0x30];
    /* 0x34 */ Unk63B314Handle* handle;
    /* 0x38 */ Unk5D0E64 stream;
    /* 0x40 */ s32 start;
    /* 0x44 */ s32 size;
    /* 0x48 */ char unk_48[0x8];
    /* 0x50 */ u8 unk_50;
    /* 0x51 */ u8 unk_51;
};

#endif
