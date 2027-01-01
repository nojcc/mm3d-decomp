// The file system service's session, for the files in src/sdk/ (docs/sdk.md). Written from the game's code.
#ifndef MM3D_SDK_FS_H
#define MM3D_SDK_FS_H

#include "global.h"

struct Unk5C67ACPool;

typedef struct Unk6A3EE8 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ struct Unk5C67ACPool* pool;
    /* 0x08 */ char unk_08[0x8];
    /* 0x10 */ u32 session;
} Unk6A3EE8;

extern "C" {
extern Unk6A3EE8 D_006A3EE8;

s32 FSUSER_InitializeWithSdkVersion(u32* session, u32 version);
s32 FSUSER_InitializeWithSdkVersion_WithSession(u32 session);
s32 FSUSER_SetPriority(u32* session, u32 priority);  // 0x1131A0
s32 FSUSER_CloseArchive(u32* handle, u64 archive);   // 0x12D908
s32 FSUSER_GetPriority(u32* session, u32* priority); // 0x1515F4
}

#endif
