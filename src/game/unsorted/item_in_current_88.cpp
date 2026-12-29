/* armcc 5.04 b82 matched TU. */
/* FUN_0021b404 (0x21B404): the record of file index of an archive's type filetypeMap[11], or NULL past the type's file
 * count: the count test of src/game/z_zar.cpp's getters, for the pointer array at 0x88.
 * FUN_0021b2b0 (0x21B2B0): the entry of that record that applies at a frame: the only one, else the one whose frame is
 * reached while the next one's is not, else the last. The game forms the entries' address once (0x21B2B8), and compares
 * the frames as floats (0x21B2EC to 0x21B31C).
 * 0x200E64 and 0x403FF8 call both. Written from the game's code: no zeldaret counterpart. */
#include "global.h"

typedef struct Unk21B2B0Entry {
    /* 0x0 */ u16 frame; // the first frame it applies to
    /* 0x2 */ s8 unk_2;
    /* 0x3 */ s8 unk_3;
    /* 0x4 */ s8 unk_4;
    /* 0x5 */ s8 unk_5;
    /* 0x6 */ char unk_6[2];
} Unk21B2B0Entry; // size = 0x8

typedef struct Unk21B2B0 {
    /* 0x0 */ char unk_0[4];
    /* 0x4 */ s8 count;
    /* 0x5 */ char unk_5[3];
    /* 0x8 */ Unk21B2B0Entry entries[1]; // count of them, by rising frame
} Unk21B2B0;

extern "C" {

Unk21B2B0Entry* FUN_0021b2b0(Unk21B2B0* self, s32 frame) {
    Unk21B2B0Entry* entries = self->entries;
    s32 i;

    if (self->count == 1) {
        return entries;
    }
    for (i = 0; i < self->count - 1; i++) {
        if (entries[i].frame <= (f32)frame && entries[i + 1].frame > (f32)frame) {
            return &entries[i];
        }
    }
    return &entries[self->count - 1];
}

Unk21B2B0* FUN_0021b404(ZARInfo* zarInfo, u32 index) {
    Unk21B2B0* item = NULL;

    if (index < (zarInfo->filetypeMap[11] == -1 ? 0 : zarInfo->fileTypes[zarInfo->filetypeMap[11]].numFiles)) {
        item = zarInfo->unk_88[index];
    }
    return item;
}
}
