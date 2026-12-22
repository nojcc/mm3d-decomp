/* armcc 5.04 b82 matched TU. */
/* FUN_00112f94 (0x112F94): a constructor: sets its four vtable pointers (the first is 0x63ABB0,
 * include/grezzo/class_0063abb0.h) and clears its fields. Written from the game's code. */
#include "global.h"

struct Unk112F94Base0 {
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
    virtual void vfunc0_13();
    virtual void vfunc0_14();
    virtual void vfunc0_15();
};

struct Unk112F94Base1 {
    virtual void vfunc1_0();
};

struct Unk112F94Base2 {
    virtual void vfunc2_0();
    virtual void vfunc2_1();
    virtual void vfunc2_2();
    virtual void vfunc2_3();
    virtual void vfunc2_4();
    virtual void vfunc2_5();
};

struct Unk112F94Base3 {
    virtual void vfunc3_0();
    virtual void vfunc3_1();
    virtual void vfunc3_2();
    virtual void vfunc3_3();
    virtual void vfunc3_4();
};

struct Unk112F94 : Unk112F94Base0, Unk112F94Base1, Unk112F94Base2, Unk112F94Base3 {
    Unk112F94();
    virtual void vfunc0_0();

    /* 0x10 */ u16 unk_10[4];
    /* 0x18 */ u8 unk_18;
    /* 0x1C */ s32 unk_1C[7];
};

Unk112F94::Unk112F94() {
    unk_10[0] = 0;
    unk_10[1] = 0;
    unk_10[2] = 0;
    unk_10[3] = 0;
    unk_18 = 0;
    unk_1C[0] = 0;
    unk_1C[1] = 0;
    unk_1C[2] = 0;
    unk_1C[3] = 0;
    unk_1C[4] = 0;
    unk_1C[5] = 0;
    unk_1C[6] = 0;
}
