/* armcc 5.04 b82 matched TU. */
/* FUN_00193f34 (0x193F34): a constructor: sets its vtable (0x63B250), its scales to 1 and the rest to 0. Written from
 * the game's code. */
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

Unk193F34::Unk193F34()
    : unk_44(0.0f), unk_48(0.0f), unk_4C(0), unk_50(0), unk_54(0), unk_6C(0), unk_70(0), unk_74(0.0f), unk_78(0.0f),
      unk_7C(0), unk_80(0), unk_84(0.0f), unk_88(0.0f), unk_8C(0), unk_90(0), unk_9B(0), unk_B4(0.0f), unk_B8(0.0f),
      unk_BC(0), unk_C0(0), unk_E8(0), unk_EC(0), unk_F0(0), unk_F4(0), unk_F8(0), unk_FC(0), unk_100(0), unk_104(0),
      unk_108(0), unk_10C(0), unk_110(0) {
}
