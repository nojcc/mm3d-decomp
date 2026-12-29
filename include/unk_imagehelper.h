// What imageHelper.cpp's two functions (0x11F1B8, 0x1112F8) work on. Nothing names these, so the names are
// placeholders.
#ifndef MM3D_UNK_IMAGEHELPER_H
#define MM3D_UNK_IMAGEHELPER_H

#include "global.h"
#include "grezzo/locked_heap.h"
#include "sound/command.h" // FUN_0015ccb4, the queue's receive

// A request to decode a picture.
struct Unk11F1B8Image {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u8 unk_04;          // which decoder FUN_001112f8 uses
    /* 0x05 */ bool unk_05;        // set once dst and work are allocated here
    /* 0x06 */ bool unk_06;        // set once FUN_001112f8 is done with it
    /* 0x08 */ u16 unk_08;         // width
    /* 0x0A */ u16 unk_0A;         // height
    /* 0x0C */ u32 unk_0C;         // the source's size
    /* 0x10 */ u32 unk_10;         // the size of dst and of work
    /* 0x14 */ const void* unk_14; // the source
    /* 0x18 */ void* unk_18;       // what is decoded
    /* 0x1C */ void* unk_1C;       // work
    /* 0x20 */ u16 unk_20;         // width rounded up to a power of two
    /* 0x22 */ u16 unk_22;         // height rounded up to a power of two
};

// The decoder object FUN_0012ece8 readies with FUN_0012eff0's bytes of work memory.
struct Unk12ECE8 {
    Unk12ECE8() : unk_04(0) {
    }
    s32 FUN_0012ece8(void* work, u32 size); // 0x12ECE8
    // 0x12ED3C: decodes src into dst
    s32 FUN_0012ed3c(void* dst, void* work, u32 dstSize, const void* src, u32 srcSize, u32 width, u32 height,
                     s32 format);

    /* 0x00 */ void* unk_00;
    /* 0x04 */ u8 unk_04; // set while it holds its work memory
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
}; // size = 0x10

// What the encoder object works with, in the memory it is given.
struct Unk122C00Work {
    /* 0x000 */ char unk_000[0x324];
    /* 0x324 */ s8 unk_324; // the last call's error, or 0
};

// The object FUN_00122c00 readies with FUN_00122ecc's bytes of work memory.
struct Unk122C00 {
    Unk122C00() : unk_04(0) {
    }
    ~Unk122C00() {
        unk_04 = 0;
    }
    s32 FUN_00122c00(void* work, u32 size, u32 count); // 0x122C00
    // 0x122D0C: encodes dst's pixels and returns the size
    u32 FUN_00122d0c(void* out, u32 outSize, const void* src, void* dst, u32 width, u32 height, s32 quality, s32 arg8,
                     s32 arg9, s32 arg10, s32 arg11);
    s32 FUN_001272a8(); // 0x1272A8: the last call's error, or -1

    /* 0x00 */ Unk122C00Work* unk_00;
    /* 0x04 */ u8 unk_04; // set while it holds its work memory
    /* 0x08 */ char unk_08[0x10];
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ char unk_1C[0xE4];
}; // size = 0x100

// What FUN_001112f8 serves: a queue of pictures.
struct Unk1112F8 {
    /* 0x0000 */ char unk_0000[0x4058];
    /* 0x4058 */ u8 unk_4058; // serves while it is set
};

extern "C" {
u32 FUN_00122ecc(u32 count);                        // 0x122ECC: the bytes Unk122C00 takes
u32 FUN_0012eff0(void);                             // 0x12EFF0: the work memory's size
void FUN_0011f1b8(void* self, Unk11F1B8Image* img); // 0x11F1B8
}

#endif
