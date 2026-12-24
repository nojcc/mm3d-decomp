// The applet service's functions, for the files in src/sdk/ (docs/sdk.md). Written from the game's code.
#ifndef MM3D_SDK_APPLET_H
#define MM3D_SDK_APPLET_H

#include "global.h"
#include "sdk/result.h"
#include "sdk/time.h"

extern "C" {

typedef struct AppletState {
    /* 0x0 */ u8 unk_0;
    /* 0x1 */ u8 unk_1;
    /* 0x2 */ s8 unk_2;
    /* 0x3 */ u8 unk_3; // FUN_0012f5f8 has been called
    /* 0x4 */ u8 unk_4;
    /* 0x5 */ char unk_5[0x3];
    /* 0x8 */ u32 unk_8;
} AppletState; // size 0xC

extern AppletState D_006A3DD8;

SdkResult APT_PreloadLibraryApplet(u32 appId);
SdkResult APT_CancelParameter(u32 checkSender, u32 sender, u32 checkReceiver, u32 receiver, s8* canceled);
SdkResult APT_PrepareToStartLibraryApplet(u32 appId);
SdkResult APT_PrepareToStartSystemApplet(u32 appId);
SdkResult APT_PrepareToJumpToHomeMenu(void);
SdkResult APT_PrepareToCloseApplication(bool cancelPreload);

void FUN_0012f858(u8 value);                    // 0x12F858: sets the byte at 0x6A3E02
SdkResult FUN_0012f5f8(void);                   // 0x12F5F8
SdkResult FUN_0012f660(void);                   // 0x12F660
SdkResult FUN_0012fefc(void);                   // 0x12FEFC
SdkResult FUN_0012ffa8(u32 appId);              // 0x12FFA8
SdkResult FUN_001246d8(bool cancel);            // 0x1246D8
SdkResult FUN_001300d8(bool all, bool* closed); // 0x1300D8
void FUN_0013f39c(s32 value);                   // 0x13F39C
void FUN_0013f3c4(s32 value);                   // 0x13F3C4
void FUN_0013f448(u8 value);                    // 0x13F448: sets the byte at 0x6A3DDB
void FUN_0012f814(s32 reply);                   // 0x12F814: answers a sleep query
void APT_ReplySleepQuery_Locked(s32 reply);
bool FUN_0013f3fc(void);           // 0x13F3FC
s32 FUN_0013f418(void);            // 0x13F418
void FUN_0013f67c(s32 enable);     // 0x13F67C
SdkResult FUN_005d07fc(u32 appId); // 0x5D07FC
SdkResult FUN_005d0b24(u32 appId); // 0x5D0B24
}

// The three results after which a request is sent again.
inline bool Applet_ShouldRetry(SdkResult result) {
    return result.value == (s32)0xC8A0CFF0 || result.value == (s32)0xE0A0CC08 || result.value == (s32)0xC8A0CC02;
}

// Sends a request with the applet lock held, every 10 ms while the service is busy.
#define APPLET_REQUEST(result, request)    \
    for (;;) {                             \
        FUN_0013f6f4();                    \
        result = (request);                \
        FUN_0013f74c();                    \
        if (!Applet_ShouldRetry(result)) { \
            break;                         \
        }                                  \
        Sdk_SleepMilliSeconds(10);         \
    }

// Puts back what FUN_0013f418 returned before a request.
inline void Applet_Restore(s32 previous) {
    if (previous) {
        if (FUN_0013f418() == 0) {
            FUN_0013f39c(1);
        }
    } else {
        if (FUN_0013f418() != 0) {
            FUN_0013f3c4(1);
        }
    }
}

#endif
