// The class whose vtable address point is 0x63B408: a buffered stream over another stream (at 0x14). No assert string
// names it.
#ifndef MM3D_CLASS_0063B408_H
#define MM3D_CLASS_0063B408_H

#include "global.h"

// The stream interface both the class and the stream it wraps implement; only the two slots read here are named.
struct Unk63B408Stream {
    virtual void vfunc_00() = 0;
    virtual void vfunc_04() = 0;
    virtual void vfunc_08() = 0;
    virtual void vfunc_0C() = 0;
    virtual void vfunc_10() = 0;
    virtual void vfunc_14() = 0;
    virtual void vfunc_18() = 0;
    virtual void vfunc_1C() = 0;
    virtual void vfunc_20() = 0;
    virtual void vfunc_24() = 0;
    virtual void vfunc_28() = 0;
    virtual void vfunc_2C() = 0;
    virtual void vfunc_30() = 0;
    virtual void vfunc_34() = 0;
    virtual void vfunc_38() = 0;
    virtual s32 GetSize() = 0;                     // 0x3C
    virtual void Seek(s32 offset, s32 whence) = 0; // 0x40
};
// Seeks within its own buffer when it has one, else passes the seek to the wrapped stream.
struct Unk63B408 : Unk63B408Stream {
    void FUN_005d5650(s32 offset, s32 whence); // [2] 0x5D5650
    /* 0x04 */ char unk_04[0x10];
    /* 0x14 */ Unk63B408Stream* inner;
    /* 0x18 */ void* buffer;
    /* 0x1C */ s32 bufferSize;
    /* 0x20 */ char unk_20[0x4];
    /* 0x24 */ s32 pos;
};

#endif
