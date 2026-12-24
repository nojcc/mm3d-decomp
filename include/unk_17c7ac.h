// The class whose vtable address point is 0x63B2A0 (built by 0x17C7AC, for the sound player) and the parts it is made
// of. No assert string names them, so the names are placeholders.
#ifndef MM3D_UNK_17C7AC_H
#define MM3D_UNK_17C7AC_H

#include "global.h"

struct Unk193F34Transform {
    Unk193F34Transform() : a(1.0f), b(1.0f), c(0.0f), d(0.0f), e(0.0f) {
    }

    /* 0x00 */ f32 a;
    /* 0x04 */ f32 b;
    /* 0x08 */ f32 c;
    /* 0x0C */ f32 d;
    /* 0x10 */ f32 e;
}; // size = 0x14

struct Unk193F34 {
    Unk193F34();
    virtual void vfunc_00();

    /* 0x004 */ char unk_04[0x2C];
    /* 0x030 */ Unk193F34Transform unk_30;
    /* 0x044 */ f32 unk_44;
    /* 0x048 */ f32 unk_48;
    /* 0x04C */ s32 unk_4C;
    /* 0x050 */ s32 unk_50;
    /* 0x054 */ s32 unk_54;
    /* 0x058 */ Unk193F34Transform unk_58;
    /* 0x06C */ s32 unk_6C;
    /* 0x070 */ s32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ s32 unk_7C;
    /* 0x080 */ s32 unk_80;
    /* 0x084 */ f32 unk_84;
    /* 0x088 */ f32 unk_88;
    /* 0x08C */ s32 unk_8C;
    /* 0x090 */ s32 unk_90;
    /* 0x094 */ char unk_094[7];
    /* 0x09B */ u8 unk_9B;
    /* 0x09C */ char unk_09C[0x18];
    /* 0x0B4 */ f32 unk_B4;
    /* 0x0B8 */ f32 unk_B8;
    /* 0x0BC */ s32 unk_BC;
    /* 0x0C0 */ s32 unk_C0;
    /* 0x0C4 */ char unk_0C4[0x24];
    /* 0x0E8 */ s32 unk_E8;
    /* 0x0EC */ s32 unk_EC;
    /* 0x0F0 */ s32 unk_F0;
    /* 0x0F4 */ s32 unk_F4;
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ s32 unk_104;
    /* 0x108 */ s32 unk_108;
    /* 0x10C */ s32 unk_10C;
    /* 0x110 */ s32 unk_110;
}; // size = 0x114

struct Unk1B5D68 {
    Unk1B5D68(); // 0x1B5D68
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20();

    /* 0x04 */ char unk_04[0x40];
};

struct Unk63B624 {
    Unk63B624() : unk_4(0), unk_8(0) {
    }
    virtual void vfunc_24();

    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
};

struct Unk1B5CB4 {
    Unk1B5CB4(); // 0x1B5CB4

    /* 0x000 */ char unk_000[0x340];
};

struct Unk63B5F4 : Unk1B5D68, Unk63B624 {
    Unk63B5F4(); // 0x194AC0
    virtual void vfunc_00();
    virtual void vfunc_24();

    /* 0x050 */ char unk_050[0xAC];
    /* 0x0FC */ u32 unk_0FC;
    /* 0x100 */ char unk_100[0x110];
    /* 0x210 */ u32 unk_210;
    /* 0x214 */ u32 unk_214;
    /* 0x218 */ Unk1B5CB4 unk_218[8];
};

struct Unk19A150 {
    Unk19A150(); // 0x19A150

    /* 0x0 */ f32 unk_0;
    /* 0x4 */ f32 unk_4;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
}; // size = 0x10

struct Unk194780 {
    Unk194780(); // 0x194780

    /* 0x000 */ char unk_000[0xC38];
}; // size = 0xC38

struct Unk17C7AC : Unk193F34 {
    Unk17C7AC(void* arg); // 0x17C7AC
    virtual void vfunc_00();

    /* 0x0114 */ Unk63B5F4 unk_0114;
    /* 0x1D2C */ char unk_1D2C[0x194];
    /* 0x1EC0 */ Unk194780 unk_1EC0;
    /* 0x2AF8 */ void* unk_2AF8;
    /* 0x2AFC */ Unk19A150 unk_2AFC[4];
    /* 0x2B3C */ char unk_2B3C[0x206];
    /* 0x2D42 */ u8 unk_2D42;
    /* 0x2D44 */ u32 unk_2D44;
    /* 0x2D48 */ u32 unk_2D48;
};

#endif
