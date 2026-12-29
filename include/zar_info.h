// An object's archive.
#ifndef MM3D_ZAR_INFO_H
#define MM3D_ZAR_INFO_H

#include "types.h"
#include "z3Dbgcheck.h"

// One file type of an object's archive; from zeldaret/oot3d (include/z3D.hpp), as ZARInfo_GetCMBByIndex reads it.
typedef struct ZARFileTypeEntry {
    /* 0x00 */ u32 numFiles;
    /* 0x04 */ u32 filesListOffset;
    /* 0x08 */ u32 typeNameOffset;
    /* 0x0C */ u32 unk_0C;
} ZARFileTypeEntry; // size = 0x10

// An object's archive (its models, skeletons and animations by file type); zeldaret/oot3d's ZARInfo, in MM3D's
// layout as far as ZARInfo_GetCMBByIndex reads it: the type map is longer than oot3d's and the CMB managers it
// makes on first use are at 0x60.
typedef struct ZARInfo {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u8* buf; // the archive; the offsets count from here
    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ ZARFileTypeEntry* fileTypes;
    /* 0x10 */ char unk_10[0x4];
    /* 0x14 */ u32* fileOffsets;
    /* 0x18 */ char unk_18[0x4];
    /* 0x1C */ s32 filetypeMap[17]; // -1 for a type the archive does not have
    /* 0x60 */ void** cmbManagers;
    /* 0x64 */ void** unk_64; // what FUN_0022dd3c returns, indexed; filetypeMap[1]
    /* 0x68 */ char unk_68[0x8];
    /* 0x70 */ struct CmabResource** cmabs;  // material animations (FUN_001f269c); filetypeMap[6]
    /* 0x74 */ CollisionHeader** colHeaders; // what FUN_0060a6f8 returns, indexed; oot3d's unk_5C at MM3D's offset
    /* 0x78 */ char unk_78[0x8];
    /* 0x80 */ void** unk_80;             // what FUN_0019880c returns, indexed; filetypeMap[9]
    /* 0x84 */ void** unk_84;             // what FUN_0060a74c returns, indexed; filetypeMap[10]
    /* 0x88 */ struct Unk21B2B0** unk_88; // what FUN_0021b404 returns, indexed; filetypeMap[11]
    /* 0x8C */ void** qdbPtrs;            // oot3d's qdbPtrs, at MM3D's offset
    /* 0x90 */ void** unk_90;             // what FUN_0060a778 returns, indexed; filetypeMap[13]
    /* 0x94 */ char unk_94[0x8];
} ZARInfo; // size = 0x9C

#endif
