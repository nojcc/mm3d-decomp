// A request to a service: written to the thread's command buffer and sent with svc 0x32 (docs/sdk.md). For the files in
// src/sdk/. Written from the game's code.
#ifndef MM3D_SDK_IPC_H
#define MM3D_SDK_IPC_H

#include "types.h"

#ifdef __CC_ARM
__svc(0x32) s32 svcSendSyncRequest(u32 handle);
#else
s32 svcSendSyncRequest(u32 handle);
#endif

// A thread's local storage.
struct ThreadLocalStorage {
    /* 0x00 */ u32 unk_00[16]; // the thread's storage slots; FUN_00121904 clears them
    /* 0x40 */ char unk_40[0x1C];
    /* 0x5C */ void* exceptionGlobals; // the C++ exception globals; FUN_00121950 sets it up
    /* 0x60 */ char unk_60[0x20];
    /* 0x80 */ u32 commandBuffer[64]; // where a request to a service is written and its answer read
};

static inline ThreadLocalStorage* GetThreadLocalStorage(void) {
#ifdef __CC_ARM
    register ThreadLocalStorage* tls __asm("cp15:0:c13:c0:3");

    return tls;
#else
    return NULL;
#endif
}

static inline u32* GetCommandBuffer(void) {
    return GetThreadLocalStorage()->commandBuffer;
}

#endif
