/* RVCT 4.1 b1049 matched TU. */
/* Opens the configuration services, cfg:u, cfg:i and cfg:s, and counts the users of each (docs/sdk.md). No assert
 * string names the file, so the name is a placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/error.h"
#include "sdk/srv.h"

typedef struct CfgUsers {
    /* 0x0 */ bool isOpen;
    /* 0x4 */ s32 count;
} CfgUsers; // size 0x8

typedef struct CfgServiceName {
    /* 0x0 */ u32 closedHandle;
    /* 0x4 */ const char* name;
} CfgServiceName; // size 0x8

extern "C" {
extern CfgServiceName D_00630AA8; // "cfg:u"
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

extern "C" {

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
}
