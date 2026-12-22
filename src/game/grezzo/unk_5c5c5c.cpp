/* armcc 5.04 b82 matched TU. */
/* FUN_005c5c5c (0x5C5C5C): a constructor: sets its two vtable pointers (the first is 0x63AB4C,
 * include/grezzo/package.h), gives it the id -1 and clears its fields. Written from the game's code. */
#include "global.h"

struct Unk5C5C5CBase0 {
    virtual void vfunc0_0();
    virtual void vfunc0_1();
    virtual void vfunc0_2();
    virtual void vfunc0_3();
    virtual void vfunc0_4();
    virtual void vfunc0_5();
    virtual void vfunc0_6();
    virtual void vfunc0_7();
    virtual void vfunc0_8();
    virtual void vfunc0_9();
    virtual void vfunc0_10();
    virtual void vfunc0_11();
    virtual void vfunc0_12();
};

struct Unk5C5C5CBase1 {
    virtual void vfunc1_0();
    virtual void vfunc1_1();
    virtual void vfunc1_2();
    virtual void vfunc1_3();
    virtual void vfunc1_4();
    virtual void vfunc1_5();
    virtual void vfunc1_6();
    virtual void vfunc1_7();
};

struct Unk5C5C5C : Unk5C5C5CBase0, Unk5C5C5CBase1 {
    Unk5C5C5C();
    virtual void vfunc0_0();

    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s32 unk_0C[14];
    /* 0x44 */ u8 unk_44;
    /* 0x48 */ s32 unk_48[13];
};

Unk5C5C5C::Unk5C5C5C() : unk_08(-1), unk_0A(0) {
    unk_0C[0] = 0;
    unk_0C[1] = 0;
    unk_0C[2] = 0;
    unk_0C[3] = 0;
    unk_0C[4] = 0;
    unk_0C[5] = 0;
    unk_0C[6] = 0;
    unk_0C[7] = 0;
    unk_0C[8] = 0;
    unk_0C[9] = 0;
    unk_0C[10] = 0;
    unk_0C[11] = 0;
    unk_0C[12] = 0;
    unk_0C[13] = 0;
    unk_44 = 0;
    unk_48[0] = 0;
    unk_48[1] = 0;
    unk_48[2] = 0;
    unk_48[3] = 0;
    unk_48[4] = 0;
    unk_48[5] = 0;
    unk_48[6] = 0;
    unk_48[7] = 0;
    unk_48[8] = 0;
    unk_48[9] = 0;
    unk_48[10] = 0;
    unk_48[11] = 0;
    unk_48[12] = 0;
}
