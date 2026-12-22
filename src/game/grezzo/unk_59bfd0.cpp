/* armcc 5.04 b82 matched TU. */
/* FUN_0059bfd0 (0x59BFD0): a constructor: sets its two vtable pointers (the first is 0x639E64) and its fields'
 * first values. Written from the game's code. */
#include "global.h"

struct Unk59BFD0Base0 {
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
    virtual void vfunc0_16();
};

struct Unk59BFD0Base1 {
    virtual void vfunc1_0();
    virtual void vfunc1_1();
    virtual void vfunc1_2();
};

class Unk59BFD0 : public Unk59BFD0Base0, public Unk59BFD0Base1 {
  public:
    Unk59BFD0();
    virtual void vfunc0_0();
    char unk_8[0x30];
    s32 unk_38[3];
    char unk_44[0x50];
    s32 unk_94[4];
    char unk_A4[0x143];
    s8 unk_1E7;
    s8 unk_1E8;
    u8 unk_1E9;
    u8 unk_1EA;
    u8 unk_1EB;
    u8 unk_1EC;
    char unk_1ED[1];
    u8 unk_1EE;
    u8 unk_1EF;
};
Unk59BFD0::Unk59BFD0() {
    unk_38[0] = 0;
    unk_38[1] = 0;
    unk_38[2] = 0;
    unk_94[0] = 0;
    unk_94[1] = 0;
    unk_94[2] = 0;
    unk_94[3] = 0;
    unk_1E7 = -1;
    unk_1E8 = -1;
    unk_1E9 = 255;
    unk_1EA = 255;
    unk_1EB = 255;
    unk_1EC = 0;
    unk_1EE = 0;
    unk_1EF = 1;
}
