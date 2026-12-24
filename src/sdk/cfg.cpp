/* RVCT 4.1 b1049 matched TU. */
/* Opens the configuration services, cfg:u, cfg:i and cfg:s, and counts the users of each; reads two bytes of one
 * configuration block (docs/sdk.md). No assert
 * string names the file, so the name is a placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/cfg.h"
#include "sdk/error.h"
#include "sdk/srv.h"

typedef struct CfgUsers {
    /* 0x0 */ bool isOpen;
    /* 0x4 */ s32 count;
} CfgUsers; // size 0x8

extern "C" {
extern CfgServiceName D_00639498; // "cfg:i"
extern CfgServiceName D_006394A0; // "cfg:s"
extern CfgUsers D_006A4554;       // of cfg:u
extern u32 D_006A455C;            // the session the requests use
extern s32 D_006B0950;            // the users of cfg:i
extern CfgUsers D_006B0954;       // of cfg:s
extern u32 D_006B09A8;            // cfg:i's session
extern u32 D_006B09AC;            // cfg:s's session
}

static inline SdkResult OpenService(u32* session, const char* name) {
    Sdk_PanicIfFailed(srvInit());
    if (*session == 0) {
        SdkResult result(srvGetServiceHandle(session, name, strlen(name), 0));
        if (result.IsFailure()) {
            return 0xD92103FB;
        }
        return result;
    }
    return 0xD8A103F9;
}

// Four bytes of block 0x130000.
typedef struct CfgBlock130000 {
    /* 0x0 */ u8 unk_0;
    /* 0x1 */ u8 unk_1;
    /* 0x2 */ u8 unk_2;
    /* 0x3 */ u8 unk_3;
} CfgBlock130000; // size 0x4

static inline SdkResult ReadBlock130000(CfgBlock130000* block) {
    return CFGU_GetConfigInfoBlk2(block, sizeof(CfgBlock130000), 0x130000);
}

extern "C" {

SdkResult FUN_00121b24(u8* out); // 0x121B24
void FUN_00121a8c(u8 value);     // 0x121A8C

SdkResult cfguInit(void) {
    if (D_006A4554.count == 0) {
        SdkResult result(OpenService(&D_006A455C, D_00630AA8.name));
        if (!result.IsFailure()) {
            D_006A4554.isOpen = true;
        } else if (result.value == (s32)0xD92103FB) {
            return result;
        }
    }
    D_006A4554.count++;
    return 0;
}

SdkResult FUN_0012db88(void) {
    if (D_006B0954.count == 0) {
        SdkResult result(FUN_0013c804(&D_006B09AC, D_006394A0.name));
        if (!result.IsFailure()) {
            D_006B0954.isOpen = true;
            D_006A455C = D_006B09AC;
        } else if (result.value == (s32)0xD92103FB) {
            return result;
        }
    }
    D_006B0954.count++;
    return 0;
}

// Ends a use of cfg:s, and closes its session with the last one.
void FUN_0012dac0(void) {
    if (D_006B0954.count > 0) {
        D_006B0954.count--;
    }
    if (D_006B0954.count == 0 && D_006B0954.isOpen) {
        D_006B0954.isOpen = false;
        SdkResult result(FUN_0013c7c0(&D_006B09AC));
        if (!result.IsFailure()) {
            D_006A455C = D_006394A0.closedHandle;
        }
    }
}

// Ends a use of cfg:i, and closes its session with the last one.
void FUN_0012db28(void) {
    if (D_006B0950 > 0) {
        D_006B0950--;
    }
    if (D_006B0950 == 0) {
        SdkResult result(FUN_0013c7c0(&D_006B09A8));
        if (!result.IsFailure()) {
            D_006B09AC = D_006A455C = D_00639498.closedHandle;
        }
    }
}

SdkResult FUN_0012dc04(void) {
    if (D_006B0950 == 0) {
        SdkResult result(FUN_0013c804(&D_006B09A8, D_00639498.name));
        if (!result.IsFailure()) {
            D_006B09AC = D_006B09A8;
            D_006A455C = D_006B09AC;
        } else if (result.value == (s32)0xD92103FB) {
            return result;
        }
    }
    D_006B0950++;
    return 0;
}

u8 FUN_00114338(void) {
    if (*(u8*)0x1FF80014 & 1) {
        return 0;
    }
    CfgBlock130000 block;
    u8 previous;
    SdkResult result(FUN_00121b24(&previous));
    if (result.IsFailure()) {
        Sdk_ThrowIfFailed(result, __current_pc());
    }
    Sdk_ThrowIfFailed(ReadBlock130000(&block), __current_pc());
    FUN_00121a8c(previous);
    if (block.unk_1 & 1) {
        return 1;
    }
    return 0;
}

u8 FUN_001143b0(void) {
    if (*(u8*)0x1FF80014 & 1) {
        return 0;
    }
    CfgBlock130000 block;
    u8 previous;
    SdkResult result(FUN_00121b24(&previous));
    if (result.IsFailure()) {
        Sdk_ThrowIfFailed(result, __current_pc());
    }
    Sdk_ThrowIfFailed(ReadBlock130000(&block), __current_pc());
    FUN_00121a8c(previous);
    return block.unk_2;
}
}
