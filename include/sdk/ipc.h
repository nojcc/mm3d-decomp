// A request to a service: written to the thread's command buffer and sent with svc 0x32 (docs/sdk.md). For the files in
// src/sdk/. Written from the game's code.
#ifndef MM3D_SDK_IPC_H
#define MM3D_SDK_IPC_H

#include "types.h"

__svc(0x32) s32 svcSendSyncRequest(u32 handle);

// A thread's local storage.
struct ThreadLocalStorage {
    /* 0x00 */ char unk_00[0x80];
    /* 0x80 */ u32 commandBuffer[64]; // where a request to a service is written and its answer read
};

static inline u32* GetCommandBuffer(void) {
    register ThreadLocalStorage* tls __asm("cp15:0:c13:c0:3");

    return tls->commandBuffer;
}

// The command word before the address of a mapped buffer, which the service uses in place. The size is a bit-field: the
// game keeps the other bits in a register of their own and ORs the size into it (0x151C4C
// and 0x151C50, 0x17AD98 to 0x17ADA4).
union MappedBufferDescriptor {
    struct {
        /* bit 0 */ u32 flags : 4;
        /* bit 4 */ u32 size : 28;
    } fields;
    u32 raw;
};

// What the service may do with the buffer. libctru's names.
#define IPC_BUFFER_R 2
#define IPC_BUFFER_W 4

// libctru's name.
static inline u32 IPC_Desc_Buffer(u32 size, u32 rights) {
    MappedBufferDescriptor descriptor;

    descriptor.raw = 8 | rights;
    descriptor.fields.size = size;
    return descriptor.raw;
}

#endif
