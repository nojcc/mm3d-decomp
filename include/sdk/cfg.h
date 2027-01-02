// The configuration services' sessions, for the files in src/sdk/ (docs/sdk.md). Written from the game's code.
#ifndef MM3D_SDK_CFG_H
#define MM3D_SDK_CFG_H

#include "global.h"
#include "sdk/result.h"

typedef struct CfgServiceName {
    /* 0x0 */ u32 closedHandle;
    /* 0x4 */ const char* name;
} CfgServiceName; // size 0x8

extern "C" {
extern CfgServiceName D_00630AA8; // "cfg:u"
extern u32 D_006A455C;            // cfg:u's session, which the requests use

SdkResult CFGU_SecureInfoGetRegion(u8* region); // 0x1622B0

SdkResult FUN_0013c7c0(u32* session); // 0x13C7C0: closes a session
}

#endif
