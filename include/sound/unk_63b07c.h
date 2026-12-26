// The class whose vtable address point is 0x63B07C (header at 0x63B074): the base of the classes at 0x639DCC and
// 0x63B09C, which keep its slots 2 and 5 and replace its slot 4 with 0x5D1174. Slot 2 (0x5D0F48) calls slot 4 with
// its third argument's address; slots 4 (0x5D0F08) and 5 (0x5D0F7C) pass their arguments to the object at +4
// (FUN_005d20cc) while the byte at +0x54 is set, and give 16 otherwise. No assert string names it.
#ifndef MM3D_SOUND_UNK_63B07C_H
#define MM3D_SOUND_UNK_63B07C_H

#include "sound/unk_63b238.h"

struct Unk63B07C {
    virtual ~Unk63B07C();                                                              // [0] 0x1651FC, [1] 0
    virtual u8 vfunc_08(void* arg1, void* arg2, u8 arg3, s32 arg4);                    // [2] 0x5D0F48
    virtual void vfunc_0C();                                                           // [3] 0
    virtual s32 vfunc_10(void* arg1, void* arg2, s32 arg3, const s8& arg4);            // [4] 0x5D0F08
    virtual u8 vfunc_14(void* arg1, void* arg2, s32 arg3, void* arg4, const s8& arg5); // [5] 0x5D0F7C

    /* 0x04 */ Unk63B238* unk_04;
    /* 0x08 */ char unk_08[0x4C];
    /* 0x54 */ u8 unk_54;
};

#endif
