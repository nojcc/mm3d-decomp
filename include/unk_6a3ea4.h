// The state of the DSP program at 0x6A3EA4: whether it is loaded, and what to load again after sleep.
#ifndef MM3D_UNK_6A3EA4_H
#define MM3D_UNK_6A3EA4_H

#include "types.h"
#include "grezzo/result.h"

typedef struct Unk6A3EA4 {
    /* 0x00 */ s8 unk_00; // FUN_005c741c: whether it unloaded the program
    /* 0x01 */ s8 loaded;
    /* 0x02 */ s8 asleep;    // unloaded by FUN_0013c9bc or FUN_005c741c
    /* 0x03 */ s8 headphone; // passed to DSP_ForceHeadphoneOut after a reload
    /* 0x04 */ u16 programMask;
    /* 0x06 */ u16 dataMask;
    /* 0x08 */ void* session;
    /* 0x0C */ char unk_0C[0xC];
    /* 0x18 */ const void* component;
    /* 0x1C */ u32 componentSize;
} Unk6A3EA4;

extern "C" {
extern Unk6A3EA4 D_006A3EA4;
extern void (*D_007B28C8[8])(void); // called before the program is unloaded
extern void (*D_007B28E8[8])(void); // called after it is loaded again

s32 DSP_LoadComponent(void* session, const void* component, u32 size, u16 programMask, u16 dataMask,
                      s8* loaded);                  // 0x151C24
s32 DSP_UnloadComponent(void* session);             // 0x151C84
s32 DSP_ForceHeadphoneOut(void* session, s8 force); // 0x151CAC
Result DSP_ReadPipeIfPossible(void* session, s32 channel, s32 peer, void* buffer, u32 size,
                              u16* read); // 0x192D34
}

#endif
