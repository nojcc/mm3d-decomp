/* RVCT 4.1 b1049 matched TU. */
/* FUN_00194ac0 (0x194AC0): the constructor of the class at vtable 0x63B5F4: its two bases, then words set to zero and
 * eight parts. No assert string names it. Its virtual functions are not defined here, so this file does not emit the
 * vtable. Written from the game's code. */
#include "global.h"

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

Unk63B5F4::Unk63B5F4() : unk_0FC(0), unk_210(0), unk_214(0) {
}
