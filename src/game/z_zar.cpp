/* armcc 5.04 b82 matched TU. */
/* From zeldaret/oot3d (https://github.com/zeldaret/oot3d, CC0-1.0), src/game/zar.cpp.
 * FUN_001987e0, oot3d's ZARInfo::GetQDBByIndex. Nine game copies share the count-test shape, so the name is FUN_.
 * MM3D's type map is longer than oot3d's, so the QDB slot is filetypeMap[12] (offset 0x4C); oot3d's is
 * filetypeMap[6]. qdbPtrs is at 0x8C. FUN_0019880c is the same test for filetypeMap[9] and the array at 0x80.
 * FUN_001f269c, oot3d's ZARInfo_GetCMABByIndex, with MM3D's type map (filetypeMap[6], the CMABs at 0x70). It shares
 * the count-test shape too, so the name is FUN_.
 * FUN_0060a778 is the same test for filetypeMap[13] and the pointer array at 0x90 (EnOkuta_Init calls it), and
 * FUN_0060a74c for filetypeMap[10] and the array at 0x84. */
#include "global.h"

extern "C" {

void* FUN_001987e0(ZARInfo* zarInfo, s32 index) {
    void* ret = NULL;
    u32 numFiles;

    if (zarInfo->filetypeMap[12] == -1) {
        numFiles = 0;
    } else {
        numFiles = zarInfo->fileTypes[zarInfo->filetypeMap[12]].numFiles;
    }

    if (numFiles > index) {
        ret = zarInfo->qdbPtrs[index];
    }
    return ret;
}

// The same count test as GetQDBByIndex, for filetypeMap[9] and the pointer array at 0x80. The list pairs
// 0x19880C with GetQDBByIndex; that copy is FUN_001987e0 (slot 12, qdbPtrs at 0x8C). Callers at 0x175CC0
// ask this one for indices 0 and 1.
void* FUN_0019880c(ZARInfo* zarInfo, s32 index) {
    void* ret = NULL;
    u32 numFiles;

    if (zarInfo->filetypeMap[9] == -1) {
        numFiles = 0;
    } else {
        numFiles = zarInfo->fileTypes[zarInfo->filetypeMap[9]].numFiles;
    }

    if (numFiles > index) {
        ret = zarInfo->unk_80[index];
    }
    return ret;
}

// The same count test for filetypeMap[1] and the pointer array at 0x64.
void* FUN_0022dd3c(ZARInfo* zarInfo, s32 index) {
    void* ret = NULL;
    u32 numFiles;

    if (zarInfo->filetypeMap[1] == -1) {
        numFiles = 0;
    } else {
        numFiles = zarInfo->fileTypes[zarInfo->filetypeMap[1]].numFiles;
    }

    if (numFiles > index) {
        ret = zarInfo->unk_64[index];
    }
    return ret;
}

// oot3d's ZARInfo::FUN_003532c0. MM3D's type map puts this slot at filetypeMap[5] (offset 0x30); oot3d's is
// filetypeMap[4]. The pointer array is colHeaders at 0x74. Callers pass the archive and use the result as a
// collision header.
CollisionHeader* FUN_0060a6f8(void* object, s32 index) {
    ZARInfo* zarInfo = (ZARInfo*)object;
    u32 numFiles;

    if (zarInfo->filetypeMap[5] == -1) {
        numFiles = 0;
    } else {
        numFiles = zarInfo->fileTypes[zarInfo->filetypeMap[5]].numFiles;
    }

    if (numFiles > index) {
        return zarInfo->colHeaders[index];
    }
    return NULL;
}

// The archive's material animation of file index, or NULL past the type's file count.
struct CmabResource* FUN_001f269c(ZARInfo* zarInfo, s32 index) {
    struct CmabResource* ret = NULL;
    u32 numFiles;

    if (zarInfo->filetypeMap[6] == -1) {
        numFiles = 0;
    } else {
        numFiles = zarInfo->fileTypes[zarInfo->filetypeMap[6]].numFiles;
    }

    if (numFiles > index) {
        ret = zarInfo->cmabs[index];
    }
    return ret;
}

// The same count test for filetypeMap[13] and the pointer array at 0x90.
void* FUN_0060a778(ZARInfo* zarInfo, s32 index) {
    void* ret = NULL;
    u32 numFiles;

    if (zarInfo->filetypeMap[13] == -1) {
        numFiles = 0;
    } else {
        numFiles = zarInfo->fileTypes[zarInfo->filetypeMap[13]].numFiles;
    }

    if (numFiles > index) {
        ret = zarInfo->unk_90[index];
    }
    return ret;
}

// The same count test for filetypeMap[10] and the pointer array at 0x84.
void* FUN_0060a74c(ZARInfo* zarInfo, s32 index) {
    void* ret = NULL;
    u32 numFiles;

    if (zarInfo->filetypeMap[10] == -1) {
        numFiles = 0;
    } else {
        numFiles = zarInfo->fileTypes[zarInfo->filetypeMap[10]].numFiles;
    }

    if (numFiles > index) {
        ret = zarInfo->unk_84[index];
    }
    return ret;
}
}
