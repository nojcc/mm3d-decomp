/* armcc 5.04 b82 matched TU. */
/* FUN_001563c0 (0x1563C0): a constructor: sets its vtable (0x63BBB4, include/grezzo/class_0063bbb4.h), keeps its
 * argument and clears its fields. Written from the game's code. */
#include "unk_141b0c.h"

struct Unk1563C0Words4 {
    Unk1563C0Words4() {
        v[0] = 0;
        v[1] = 0;
        v[2] = 0;
        v[3] = 0;
    }

    s32 v[4];
};

struct Unk1563C0Words3 {
    Unk1563C0Words3() {
        v[0] = 0;
        v[1] = 0;
        v[2] = 0;
    }

    s32 v[3];
};

struct Unk1563C0Words13 {
    Unk1563C0Words13() {
        v[0] = 0;
        v[1] = 0;
        v[2] = 0;
        v[3] = 0;
        v[4] = 0;
        v[5] = 0;
        v[6] = 0;
        v[7] = 0;
        v[8] = 0;
        v[9] = 0;
        v[10] = 0;
        v[11] = 0;
        v[12] = 0;
    }

    s32 v[13];
};

struct Unk1563C0Bytes4 {
    Unk1563C0Bytes4() {
        v[0] = 0;
        v[1] = 0;
        v[2] = 0;
        v[3] = 0;
    }

    u8 v[4];
};

struct Unk1563C0Base {
    Unk1563C0Base(void* arg) : unk_004(arg) {
        unk_008[0] = 0;
        unk_008[1] = 0;
        unk_008[2] = 0;
        unk_008[3] = 0;
    }
    virtual void vfunc_00();

    /* 0x004 */ void* unk_004;
    /* 0x008 */ s32 unk_008[4];
};

struct Unk1563C0 : Unk1563C0Base {
    Unk1563C0(void* arg);
    virtual void vfunc_00();

    /* 0x018 */ Unk1563C0Bytes4 unk_018;
    /* 0x01C */ Unk1563C0Words13 unk_01C;
    /* 0x050 */ char unk_050[0xF0];
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ Unk141B0C unk_144;
    /* 0x154 */ Unk1563C0Words3 unk_154;
    /* 0x160 */ char unk_160[0x1C];
    /* 0x17C */ Unk1563C0Words4 unk_17C;
};

Unk1563C0::Unk1563C0(void* arg) : Unk1563C0Base(arg), unk_140(0) {
}
