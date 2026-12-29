// The class whose vtable address point is 0x63BC4C (header at 0x63BC44). No assert string names it. Slot 0 (0x5E6308)
// is the destructor: it drops the resource's user count. Slots 1 and 2 are 0 (--vfe).
#ifndef MM3D_CLASS_0063BC4C_H
#define MM3D_CLASS_0063BC4C_H

#include "global.h"
#include "grezzo/class_0063bbb4.h"
#include "grezzo/gpu_command_buffer.h"

// A stored command list, kept in one buffer or two (FUN_00132a68 makes it, FUN_00132b34 copies into it).
struct Unk132B34 {
    /* 0x00 */ void* unk_00; // the allocation
    /* 0x04 */ void* unk_04;
    /* 0x08 */ void* unk_08;
    /* 0x0C */ u32 capacity;
    /* 0x10 */ u32 size;
    /* 0x14 */ char unk_14[0x4];
    /* 0x18 */ u8 unk_18; // two buffers
};

struct Unk132CB0 {
    /* 0x0 */ Unk132B34* list;
};

struct Unk63BC4CParams {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ u16 unk_1C;
};

struct Unk63BC4CState {
    /* 0x000 */ char unk_000[0x244];
    /* 0x244 */ s32 unk_244; // slot 4 does its work only from 3 up
};

struct Unk63BC4C {
    virtual ~Unk63BC4C();    // [0] 0x5E6308, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(); // [2] 0
    virtual void vfunc_0C(); // [3] 0x5E6198
    virtual void vfunc_10(); // [4] 0x5E6140

    /* 0x004 */ u8 unk_004;
    /* 0x005 */ u8 unk_005;
    /* 0x006 */ u8 unk_006;
    /* 0x007 */ u8 unk_007;
    /* 0x008 */ char unk_008[0x2];
    /* 0x00A */ u8 unk_00A;
    /* 0x00B */ char unk_00B[0x5];
    /* 0x010 */ GpuCommandBuffer unk_010;
    /* 0x01C */ char unk_01C[0x4];
    /* 0x020 */ Unk132B34 unk_020;
    /* 0x03C */ Unk132B34 unk_03C;
    /* 0x058 */ u32 unk_058;
    /* 0x05C */ char unk_05C[0x528];
    /* 0x584 */ Unk63BC4CParams** unk_584;
    /* 0x588 */ Unk63BC4CState* unk_588;
    /* 0x58C */ Unk63BBB4Resource* res;
    /* 0x590 */ Unk140E10* unk_590;
};

extern "C" {
void FUN_00132758(void* arg);                                                               // 0x132758
void FUN_001327f0(void* arg);                                                               // 0x1327F0
void FUN_001320c4(void* self);                                                              // 0x1320C4
void FUN_00166da0(Unk63BC4C* self);                                                         // 0x166DA0
void FUN_00132380(Unk63BC4C* self);                                                         // 0x132380
void FUN_00132408(Unk63BC4C* self);                                                         // 0x132408
void FUN_00132a68(Unk132B34* list, const void* src, u32 size, u32 capacity, u8 twoBuffers); // 0x132A68
void FUN_00132b34(Unk132B34* list, const void* src, u32 size);                              // 0x132B34
void FUN_00132c84(Unk132CB0* finder, u32 value, u32 offset);                                // 0x132C84
void FUN_00132cb0(Unk132CB0* finder);                                                       // 0x132CB0
void FUN_005e5c70(Unk63BC4C* self);                                                         // 0x5E5C70
}

#endif
