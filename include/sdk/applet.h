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
} AppletState; // size 0x8

extern AppletState D_006A3DD8;

// A handle the game's callers pass on to the applet calls. The pool words at 0x104220, 0x11E6FC, 0x124684 and others
// hold 0x6A3DE0 itself, and the static initialiser 0x6191FC clears it by its own address (0x619228-0x619230), while
// 0x13F4FC and 0x154C30 read it at +8 from D_006A3DD8.
extern u32 D_006A3DE0;

// The applet service's session, which the requests use.
extern u32 D_006A454C;

// The rest of the applet library's state, after AppletState and its lock.
typedef struct Unk6A3DF8 {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ s8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ s8 unk_07;
    /* 0x08 */ s8 unk_08;
    /* 0x09 */ s8 unk_09;
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ s8 unk_0D;
    /* 0x0E */ char unk_0E[0x2];
    /* 0x10 */ u32 unk_10; // FUN_00123d38 sets it to 6 or 7
    /* 0x14 */ u32 appId;  // this application's, which it passes to APT_NotifyToWait
    /* 0x18 */ u32 unk_18; // FUN_00108a9c's; only its low 3 bits are read, as one number
} Unk6A3DF8;               // size 0x1C

extern Unk6A3DF8 D_006A3DF8;

// What the last wait for an applet (FUN_00124090) gave; FUN_00124784 stores it.
typedef struct Unk6A4540 {
    /* 0x0 */ u8 unk_0; // 1 once there is an answer
    /* 0x1 */ u8 unk_1; // what FUN_00124090 returned
    /* 0x2 */ char unk_2[0x2];
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
} Unk6A4540; // size 0xC

extern Unk6A4540 D_006A4540;

SdkResult APT_PreloadLibraryApplet(u32 appId);
s32 APT_SendCaptureBufferInfo(const void* info, u32 size);
s32 APT_SendCaptureBufferInfo_Locked(const void* info, u32 size);
SdkResult APT_CancelParameter(u32 checkSender, u32 sender, u32 checkReceiver, u32 receiver, s8* canceled);
SdkResult APT_PrepareToStartLibraryApplet(u32 appId);
SdkResult APT_PrepareToStartSystemApplet(u32 appId);
SdkResult APT_PrepareToJumpToHomeMenu(void);
SdkResult APT_PrepareToCloseApplication(bool cancelPreload);

bool FUN_0011508c(void);                        // 0x11508C
u32 FUN_0012f7f0(void);                         // 0x12F7F0
bool FUN_00154270(void);                        // 0x154270
void FUN_0012f858(u8 value);                    // 0x12F858: sets the byte at 0x6A3E02
SdkResult FUN_0012f5f8(void);                   // 0x12F5F8
SdkResult FUN_0012f660(void);                   // 0x12F660
SdkResult FUN_0012fefc(void);                   // 0x12FEFC
SdkResult FUN_0012ffa8(u32 appId);              // 0x12FFA8
SdkResult FUN_001246d8(bool cancel);            // 0x1246D8
SdkResult FUN_001300d8(bool all, bool* closed); // 0x1300D8
void FUN_0013f39c(s32 value);                   // 0x13F39C
void FUN_0013f3c4(s32 value);                   // 0x13F3C4
void FUN_0013f448(u8 value);                    // 0x13F448: sets the byte at 0x6A3E03
void FUN_0012f814(s32 reply);                   // 0x12F814: answers a sleep query
// Shuts the application down.
SdkResult FUN_00124488(const void* param, u32 paramSize, u32 handle); // 0x124488
void APT_ReplySleepQuery_Locked(s32 reply);
bool FUN_0013f3fc(void);           // 0x13F3FC
s32 FUN_0013f418(void);            // 0x13F418
void FUN_0013f67c(s32 enable);     // 0x13F67C
SdkResult FUN_005d07fc(u32 appId); // 0x5D07FC
SdkResult FUN_005d0b24(u32 appId); // 0x5D0B24

// 0x130270
SdkResult APT_SleepSystem(u32 unk_0, u32 unk_4);

// 0x1302A8
SdkResult APT_InquireNotification(u32 appId, u8* notification);

// 0x1302EC
SdkResult APT_Enable(u32 attributes);

// 0x108C90
SdkResult APT_SetScreenCapturePostPermission(u8 permission);

// 0x115420
SdkResult APT_CancelLibraryApplet(bool all);

// 0x115374
SdkResult APT_Initialize(u32 appId, u32 attributes, u32* signalEvent, u32* resumeEvent);

// 0x1153C4
SdkResult APT_GetLockHandle(u32* lockHandle, u32 flags, u32* unk_8, u32* unk_C);

// 0x13FB64
SdkResult APT_GetAppletManInfo(u8 position, u8* outPosition, u32* requestedAppId, u32* homeMenuAppId,
                               u32* currentAppId);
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
