// The streams a sound archive makes in memory the caller gives it: one over a part of a file (vtable address point
// 0x63B2DC), and one that reads a wave through it (0x63B3D0). Both share the 22 slots below, most of them 0 (--vfe
// removed them). Written from the game's code; no assert string names them, so the names are placeholders.
#ifndef MM3D_SOUND_ARCHIVE_STREAM_H
#define MM3D_SOUND_ARCHIVE_STREAM_H

#include "global.h"
#include "grezzo/class_0063acdc.h"
#include "sdk/error.h"

extern "C" {
// Calls slot 12 of obj's vtable when obj is not NULL.
void FUN_001515dc(void* obj); // 0x1515DC
}

struct Unk63B3D0Base {
    Unk63B3D0Base() : unk_04(0), unk_0C(0), unk_10(0) {
    }
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20();
    virtual s32 vfunc_24(void* buffer, u32 size); // [9] reads; gives how much, or -1
    virtual void vfunc_28();
    virtual void vfunc_2C();
    virtual void vfunc_30();
    virtual void vfunc_34();
    virtual void vfunc_38(); // [14] closes
    virtual void vfunc_3C();
    virtual void vfunc_40(s32 offset, s32 whence); // [16] seeks
    virtual void vfunc_44();
    virtual void vfunc_48();
    virtual void vfunc_4C();
    virtual void vfunc_50();
    virtual s32 vfunc_54(); // [21] the position

    /* 0x04 */ u8 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
}; // size = 0x14

// A stream position: seeking from the start (0), the current position (1) or the end (2).
struct Unk5D0E64 {
    void FUN_005d0e64(s32 offset, s32 whence); // 0x5D0E64
    s32 FUN_005d0ec4(s32 count);               // 0x5D0EC4: moves on by count, within the size; gives the position

    /* 0x00 */ s32 size;
    /* 0x04 */ s32 pos;
};

struct Unk5D4B78Handle : Unk13C184File {
    s32 ReadOrFail(void* buffer, u32 size); // how much it read; a failure is a fatal error
};

// The file under the stream (its vtable is 0x63AC9C's). A failed result is kept in unk_18 while unk_1C is set, and is a
// fatal error while it is not.
struct Unk5D4B78File {
    bool Seek(s64 offset, s32 base = 0);
    bool Read(s32* bytesRead, void* buffer, u32 size);

    /* 0x00 */ void* vtable;
    /* 0x04 */ Unk5D4B78Handle file; // bit 0 of its handle is a flag
    /* 0x18 */ SdkResult unk_18;
    /* 0x1C */ u8 unk_1C;
};

typedef void (*Unk63B148ChildCallback)(s32 result, void* arg);

// Gives the stream back to what made it.
typedef void (*Unk63B148ChildClose)(void* stream, void* owner);

// The stream over a part of a file. SeqPlayerMgr's archive (Unk63B148) and the archive in memory (Unk63B204) make it.
struct Unk63B148Child : Unk63B3D0Base {
    Unk63B148Child(const char* path, void* arg2, u32 start, s8 arg4, Unk63B148ChildClose close,
                   void* owner);                                                               // 0x5D4D68
    Unk63B148Child(void* parent, s32 start, s32 size, Unk63B148ChildClose close, void* owner); // 0x5D4EF0
    virtual void vfunc_00();
    virtual s32 vfunc_24(void* buffer, u32 size);  // [9] 0x5D4B78
    virtual void vfunc_38();                       // [14] 0x5D4D18
    virtual void vfunc_3C();                       // [15] 0x60BB88
    virtual void vfunc_40(s32 offset, s32 whence); // [16] 0x5D4CB4: within the window, clamped
    virtual void vfunc_4C();                       // [19] 0x60BB80
    virtual s32 vfunc_54();                        // [21] 0x60BB68: the position within the window
    bool FUN_005d4af8(s32 priority);               // 0x5D4AF8

    void Report(s32 result) {
        if (callback != NULL) {
            callback(result, callbackArg);
        }
    }

    /* 0x14 */ char unk_14[0x20];
    /* 0x34 */ Unk5D4B78File* file;
    /* 0x38 */ Unk5D0E64 stream;
    /* 0x40 */ s32 start;
    /* 0x44 */ s32 size;
    /* 0x48 */ Unk63B148ChildCallback callback;
    /* 0x4C */ void* callbackArg;
    /* 0x50 */ u8 unk_50; // set when it was built
    /* 0x51 */ u8 unk_51;
    /* 0x52 */ u8 unk_52;
}; // size = 0x54

// The stream that reads a wave through another. While unk_18 and unk_1C are both set, it keeps the position itself.
struct Unk63B3D0 : Unk63B3D0Base {
    Unk63B3D0(Unk63B3D0Base* stream); // 0x5D56D8
    virtual void vfunc_00();
    virtual void vfunc_0C();                       // [3] 0x60C2F8
    virtual s32 vfunc_24(void* buffer, u32 size);  // [9] 0x5D5504
    virtual void vfunc_38();                       // [14] 0x5D56C8
    virtual void vfunc_3C();                       // [15] 0x60C318
    virtual void vfunc_40(s32 offset, s32 whence); // [16] 0x5D5650
    virtual void vfunc_4C();                       // [19] 0x60C308
    virtual s32 vfunc_54();                        // [21] 0x60C2CC

    /* 0x14 */ Unk63B3D0Base* unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
}; // size = 0x28

extern "C" {
void FUN_005d54f0(Unk63B3D0* self, s32 arg1, s32 arg2); // 0x5D54F0
void FUN_005d1e08(void* stream, void* owner);           // 0x5D1E08: keeps the stream in its Unk63B204, under the lock
void FUN_005d5784(void* stream, void* owner);           // 0x5D5784: keeps it in its Unk63B148, under the lock
}

#endif
