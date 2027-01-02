// Requests to the gsp::Gpu service (docs/sdk.md), with libctru's names. Written from the game's code.
#ifndef MM3D_SDK_GSPGPU_H
#define MM3D_SDK_GSPGPU_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 GSPGPU_SaveVramSysArea(u32* handle);            // 0x1541A4
s32 GSPGPU_RestoreVramSysArea(u32* handle);         // 0x1541CC
s32 GSPGPU_TriggerCmdReqQueue(u32* handle);         // 0x164F24
s32 GSPGPU_SetLcdForceBlack(u32* handle, u8 flags); // 0x164EEC

// 0x114FF0
s32 GSPGPU_SetInternalPriorities(u32* handle, u32 priority, u32 priorityWithDmaRequest);

// 0x13F2E8
s32 GSPGPU_FlushDataCache(u32* handle, u32 process, const void* address, u32 size);

// 0x13F27C
s32 GSPGPU_AcquireRight(u32* handle, u32 process, s8 flags);

// 0x1541F4
s32 GSPGPU_RegisterInterruptRelayQueue(u32* handle, u32 eventHandle, u32 flags, u32* memHandle, u32* threadId);

#ifdef __cplusplus
}
#endif

#endif
