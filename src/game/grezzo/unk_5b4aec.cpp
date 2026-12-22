/* armcc 5.04 b82 matched TU. */
/* FUN_005b4aec (0x5B4AEC): a constructor: sets its two vtable pointers (the first is 0x63A3DC), clears a field and
 * copies the four pairs at 0x620F48. Written from the game's code. */
#include "global.h"

struct Unk5B4AECPair {
    /* 0x0 */ s32 unk_0;
    /* 0x4 */ s32 unk_4;
};

struct Unk5B4AECBase0 {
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

struct Unk5B4AECBase1 {
    virtual void vfunc1_0();
    virtual void vfunc1_1();
    virtual void vfunc1_2();
};

struct Unk5B4AEC : Unk5B4AECBase0, Unk5B4AECBase1 {
    Unk5B4AEC();
    virtual void vfunc0_0();

    /* 0x008 */ char unk_008[0x48];
    /* 0x050 */ s32 unk_050;
    /* 0x054 */ char unk_054[0x73C];
    /* 0x790 */ Unk5B4AECPair unk_790[4];
};

Unk5B4AEC::Unk5B4AEC() {
    unk_050 = 0;

    const Unk5B4AECPair* src = (const Unk5B4AECPair*)D_00620F48;
    for (s32 i = 0; i < 4; i++) {
        unk_790[i] = *src++;
    }
}
