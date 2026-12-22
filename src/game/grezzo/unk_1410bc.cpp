/* armcc 5.04 b82 matched TU. */
/* FUN_001410bc (0x1410BC): a constructor: sets its vtable (0x63BCE4, include/grezzo/class_0063bce4.h), keeps its
 * argument and clears its fields. Written from the game's code. */
#include "unk_141b0c.h"

struct Unk1410BCWords4 {
    Unk1410BCWords4() {
        v[0] = 0;
        v[1] = 0;
        v[2] = 0;
        v[3] = 0;
    }

    s32 v[4];
};

struct Unk1410BCWords13 {
    Unk1410BCWords13() {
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

struct Unk1410BCBytes4 {
    Unk1410BCBytes4() {
        v[0] = 0;
        v[1] = 0;
        v[2] = 0;
    }

    u8 v[4];
};

struct Unk1410BCBase {
    Unk1410BCBase(void* arg) : unk_004(arg) {
        unk_008[0] = 0;
        unk_008[1] = 0;
        unk_008[2] = 0;
        unk_008[3] = 0;
    }
    virtual void vfunc_00();

    /* 0x004 */ void* unk_004;
    /* 0x008 */ s32 unk_008[4];
};

struct Unk1410BC : Unk1410BCBase {
    Unk1410BC(void* arg);
    virtual void vfunc_00();

    /* 0x018 */ Unk1410BCBytes4 unk_018;
    /* 0x01C */ Unk1410BCWords13 unk_01C;
    /* 0x050 */ char unk_050[0xF0];
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ Unk141B0C unk_144;
    /* 0x154 */ Unk1410BCWords4 unk_154;
    /* 0x164 */ u8 unk_164;
    /* 0x168 */ Unk1410BCWords4 unk_168;
};

Unk1410BC::Unk1410BC(void* arg) : Unk1410BCBase(arg), unk_140(0), unk_164(0) {
}
