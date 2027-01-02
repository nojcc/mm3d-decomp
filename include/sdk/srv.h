// The service manager's functions, for the files in src/sdk/ (docs/sdk.md). Written from the game's code.
#ifndef MM3D_SDK_SRV_H
#define MM3D_SDK_SRV_H

#include "sdk/result.h"
#include "types.h"

extern "C" {
u32 strlen(const char* s);
s32 strncmp(const char* a, const char* b, u32 n);
SdkResult srvInit(void);                                                                // 0x15209C
SdkResult srvGetServiceHandle(u32* out, const char* name, s32 length, s32 flags);       // 0x16356C
SdkResult srvGetServiceHandleDirect(u32* out, const char* name, s32 length, s32 flags); // 0x12EC2C, the request
SdkResult FUN_0013c804(u32* session, const char* name);                                 // 0x13C804

// The session to the port "srv:", which the requests use.
extern u32 D_006B08C8;

// 0x114D10
SdkResult srvEnableNotification(u32* semaphore);

// 0x122BC4
SdkResult srvReceiveNotification(u32* notificationId);

// 0x193954
SdkResult srvPublishToSubscriber(u32 notificationId, u32 flags);
}

#endif
