// The class whose vtable address point is 0x63B4A8 (header at 0x63B4A0): nine pairs of a key and a value at +0x218. Its
// second base is at +0xC (vtable address point 0x63B4C8). No assert string names it. Only the slots the C needs are
// declared by their meaning.
#ifndef MM3D_SOUND_UNK_63B4A8_H
#define MM3D_SOUND_UNK_63B4A8_H

#include "global.h"

struct Unk63B4A8Base {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual s32 vfunc_10(s32 key);

    /* 0x4 */ char unk_4[0x8];
}; // size = 0xC

struct Unk63B4A8Base2 {
    virtual void Base2_vfunc_00();
    virtual void Base2_vfunc_04();
    virtual s32 Base2_vfunc_08(s32 key, s32 value);
    virtual void Base2_vfunc_0C();
    virtual s32 Base2_vfunc_10(s32 key);
};

struct Unk63B4A8Pair {
    /* 0x0 */ s32 key;
    /* 0x4 */ s32 value;
};

struct Unk63B4A8 : Unk63B4A8Base, Unk63B4A8Base2 {
    virtual void vfunc_00();                        // [0] 0x5D5BD0
    virtual void vfunc_08();                        // [2] 0x5D5B2C: clears the pairs
    virtual s32 vfunc_10(s32 key);                  // [4] 0x60CBD0: the value of key, else 0
    virtual s32 Base2_vfunc_08(s32 key, s32 value); // [2] of the second vtable, 0x614004: sets it, gives the old one
    virtual s32 Base2_vfunc_10(s32 key);            // [4] of the second vtable: 0x6146F0

    /* 0x010 */ char unk_010[0x208];
    /* 0x218 */ Unk63B4A8Pair pairs[9];
};

#endif
