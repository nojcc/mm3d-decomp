/* armcc 5.04 b82 matched TU. */
/* FUN_0059de40 (0x59DE40): the constructor of a map's entry, the class at vtable 0x639ED4. Written from the game's
 * code. */
#include "global.h"
#include "grezzo/class_0063c740.h"

struct Unk109108 {
    Unk109108(); // 0x109108

    /* 0x000 */ char unk_000[0xC10];
}; // size = 0xC10

struct Unk59DE40 {
    Unk59DE40();
    virtual void vfunc_00();

    /* 0x0004 */ char unk_0004[0x20];
    /* 0x0024 */ Unk1F202C unk_0024;
    /* 0x0050 */ Unk1F202C unk_0050;
    /* 0x007C */ Unk109108 unk_007C;
    /* 0x0C8C */ Unk109108 unk_0C8C;
    /* 0x189C */ Unk109108 unk_189C;
    /* 0x24AC */ char unk_24AC[0x14];
    /* 0x24C0 */ u32 unk_24C0;
    /* 0x24C4 */ u32 unk_24C4;
    /* 0x24C8 */ u32 unk_24C8;
    /* 0x24CC */ u32 unk_24CC;
    /* 0x24D0 */ u32 unk_24D0;
    /* 0x24D4 */ u32 unk_24D4;
    /* 0x24D8 */ u32 unk_24D8;
    /* 0x24DC */ u32 unk_24DC;
    /* 0x24E0 */ u32 unk_24E0;
    /* 0x24E4 */ char unk_24E4[0xAE];
    /* 0x2592 */ u8 unk_2592;
    /* 0x2593 */ u8 unk_2593;
};

Unk59DE40::Unk59DE40()
    : unk_24C0(0), unk_24C4(0), unk_24C8(0), unk_24CC(0), unk_24D0(0), unk_24D4(0), unk_24D8(0), unk_24DC(0),
      unk_24E0(0), unk_2592(19), unk_2593(0) {
}
