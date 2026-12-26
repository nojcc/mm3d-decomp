// How loud a sound is, and from where, for each listener: the class whose vtable address point is 0x63B0F4 (header at
// 0x63B0EC). Written from the game's code; no assert string names any of this, so the names are placeholders.
#ifndef MM3D_SOUND_UNK_63B0F4_H
#define MM3D_SOUND_UNK_63B0F4_H

#include "global.h"

// Where a sound is, and what of its 3D part is used.
struct Unk5D156C {
    /* 0x00 */ f32 unk_00[3];
    /* 0x0C */ char unk_0C[0xC];
    /* 0x18 */ u32 unk_18; // 1: the volume, 2: the priority, 4 and 8: where it is, 0x10: the filter
    /* 0x1C */ char unk_1C[0xD];
    /* 0x29 */ u8 unk_29; // set: the pitch as well
};

// A listener.
struct Unk5D1AB4 {
    /* 0x00 */ char unk_00[0x4C];
    /* 0x4C */ f32 unk_4C; // no closer than this
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ char unk_54[0x4];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C; // no more than this
};

// What comes out. Unlike the player's settings, it has no constructor out of line.
struct Unk5D137COut {
    Unk5D137COut() {
        unk_00 = 1.0f;
        unk_04 = 1.0f;
        unk_08 = 0.0f;
        unk_0C = 0.0f;
        unk_10 = 0.0f;
        unk_14 = 0.0f;
        unk_18 = 0.0f;
        unk_20 = 0;
        unk_1C = 0;
        unk_24 = 0;
    }

    /* 0x00 */ f32 unk_00; // the volume
    /* 0x04 */ f32 unk_04; // the pitch
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20; // the priority
    /* 0x24 */ s32 unk_24;
}; // size = 0x28

struct Unk63B0F4 {
    Unk63B0F4();                                                                                 // 0x5D15D0
    virtual void vfunc_00();                                                                     // [0] 0x5D1608
    virtual void vfunc_04();                                                                     // [1] 0
    virtual void vfunc_08(void* manager, const Unk5D156C* sound, void* arg3, Unk5D137COut* out); // [2] 0x5D156C
    virtual s32 vfunc_0C(void* manager, const Unk5D156C* sound, void* arg3);                     // [3] 0x5D1304
    virtual void vfunc_10(void* manager, const Unk5D156C* sound, void* arg3, u32 flags,
                          Unk5D137COut* out); // [4] 0x5D137C

    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
}; // size = 0x14

extern "C" {
void FUN_005d1ab4(void* manager, const Unk5D1AB4* listener, const Unk5D156C* sound, f32* out, f32 distance); // 0x5D1AB4
}

#endif
