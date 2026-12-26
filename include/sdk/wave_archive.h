// A reader of a wave archive, the file whose magic is "CWAR"; FUN_00194668 sets one up. Nothing names the types, so the
// names are placeholders. Written from the game's code.
#ifndef MM3D_SDK_WAVE_ARCHIVE_H
#define MM3D_SDK_WAVE_ARCHIVE_H

#include "global.h"

struct Unk199148Entry {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 offset; // from the data block's first byte after its 8-byte header
    /* 0x8 */ u32 unk_8;
};

struct Unk199148Table {
    const Unk199148Entry& Get(u32 index) const {
        return entries[index];
    }

    /* 0x0 */ u32 count;
    /* 0x4 */ Unk199148Entry entries[1];
};

// The file's data block; a wave's offset is from its first byte after the header.
struct Unk199148Data {
    /* 0x0 */ char unk_0[8];
    /* 0x8 */ u8 bytes[1];
};

struct Unk199148 {
    Unk199148(void* file, s8 hasWaves); // 0x194668
    bool Has(u32 index);

    /* 0x0 */ void* file;
    /* 0x4 */ Unk199148Table* table;
    /* 0x8 */ void** waves; // where each wave is, when the file has room for that; else NULL
    /* 0xC */ bool isValid;
}; // size = 0x10

extern "C" {
void* FUN_00199148(Unk199148* self, u32 index);             // 0x199148: a wave, or NULL
void* FUN_001945e4(Unk199148* self, u32 index, void* wave); // 0x1945E4: puts a wave in its place, gives the old one
}

// Whether a wave can be read.
inline bool Unk199148::Has(u32 index) {
    if (!isValid) {
        return false;
    }
    return FUN_00199148(this, index) != NULL;
}

#endif
