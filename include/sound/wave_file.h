// Reading the sound library's wave files, "CWAV". Written from the game's code; no assert string names the types, so
// the names are placeholders.
#ifndef MM3D_SOUND_WAVE_FILE_H
#define MM3D_SOUND_WAVE_FILE_H

#include "sound/track.h"

// Where a block of a file is: its type, and its offset from the file's start.
struct Unk60EC9CBlock {
    /* 0x0 */ u16 type;
    /* 0x2 */ u16 unk_2;
    /* 0x4 */ u32 offset;
    /* 0x8 */ u32 size;
};

struct Unk60EC9C {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ u16 blockCount;
    /* 0x12 */ u16 unk_12;
    /* 0x14 */ Unk60EC9CBlock blocks[1];
};

// A reader: the information block's and the data block's contents, NULL for a file that is not right.
struct Unk5D5440 {
    Unk5D5440(const void* file, s8 arg2); // 0x5D5440

    /* 0x0 */ const void* info;
    /* 0x4 */ const void* data;
    /* 0x8 */ s8 unk_8;
}; // size = 0xC

extern "C" {
bool FUN_0060bfe4(Unk5D5440* self, Unk5D60F8Info* info, s32 arg2); // 0x60BFE4: what an output is started with
const void* FUN_0060ed7c(const Unk5D5440* self, u32 offset);       // 0x60ED7C: where samples are
const void* FUN_0060ec9c(const Unk60EC9C* file);                   // 0x60EC9C: the data block
}

#endif
