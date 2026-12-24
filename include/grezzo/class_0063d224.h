// The class whose vtable address point is 0x63D224 (header at 0x63D21C): a message's elements, as the text parser
// leaves them (docs/message.md, "Parsing"). It has two bases: a list, and at +4 (vtable 0x63D33C) what the parser
// calls, one method for a run of characters and the rest for the control codes. No assert string names any of them.
#ifndef MM3D_CLASS_0063D224_H
#define MM3D_CLASS_0063D224_H

#include "global.h"

// The first base of Unk63D224 and of Unk63D570 (include/grezzo/class_0063d570.h): a list of message elements.
struct Unk63D224List {
    virtual s32 vfunc_00();            // [0] how many
    virtual void* vfunc_04(s32 index); // [1] one of them
    virtual ~Unk63D224List();          // [2], [3]
}; // size = 0x4

// The second base. Its slots come after the list's four in Unk63D224's own vtable, so each is named by its offset
// there. The addresses are the ones in Unk63D224's second vtable: its overrides, entered with this at +4.
struct Unk63D224Handler {
    virtual void vfunc_10(s32 arg); // [0] 0x6182F0
    virtual void vfunc_14(s32 arg); // [1] 0x6182CC
    virtual void vfunc_18();        // [2] 0x616ED0
    virtual void vfunc_1C();        // [3] 0x616DE8
    virtual void vfunc_20();        // [4] 0x616E5C
    virtual void vfunc_24();        // [5] 0x617D6C
    virtual void vfunc_28();        // [6] 0x607F48
    virtual void vfunc_2C();        // [7] 0x608240
    virtual void vfunc_30();        // [8] 0x617E6C
    virtual void vfunc_34();        // [9] 0x617D44
    virtual void vfunc_38();        // [10] 0x617DD0
    virtual void vfunc_3C();        // [11] 0x607B20
    virtual void vfunc_40();        // [12] 0x61812C
    virtual void vfunc_44();        // [13] 0x617BA4
    virtual void vfunc_48();        // [14] 0x617FF8
    virtual void vfunc_4C();        // [15] 0x617FA0
    virtual void vfunc_50();        // [16] 0x617F74
    virtual void vfunc_54();        // [17] 0x617FCC
    virtual void vfunc_58();        // [18] 0x618154
    virtual void vfunc_5C();        // [19] 0x618024
    virtual void vfunc_60();        // [20] 0x617E94
    virtual void vfunc_64();        // [21] 0x617DA8
    virtual void vfunc_68();        // [22] 0x6179F4
    virtual void vfunc_6C();        // [23] 0x617C58
    virtual void vfunc_70();        // [24] 0x61817C
    virtual void vfunc_74();        // [25] 0x607BF0
    virtual void vfunc_78();        // [26] 0x618230
    virtual void vfunc_7C();        // [27] 0x6181B8
    virtual void vfunc_80();        // [28] 0x6182A4
    virtual void vfunc_84();        // [29] 0x617950
    virtual void vfunc_88();        // [30] 0x6176CC
    virtual void vfunc_8C();        // [31] 0x61827C
    virtual void vfunc_90();        // [32] 0x6181E0
    virtual void vfunc_94();        // [33] 0x618208
    virtual void vfunc_98();        // [34] 0x617AD4
    virtual void vfunc_9C();        // [35] 0x618104
    virtual void vfunc_A0();        // [36] 0x61777C
    virtual void vfunc_A4();        // [37] 0x61761C
    virtual void vfunc_A8();        // [38] 0x617568
    virtual void vfunc_AC();        // [39] 0x6178D4
    virtual void vfunc_B0();        // [40] 0x6174EC
    virtual void vfunc_B4();        // [41] 0x61712C
    virtual void vfunc_B8();        // [42] 0x616F44
    virtual void vfunc_BC();        // [43] 0x617214
    virtual void vfunc_C0();        // [44] 0x616BEC
    virtual void vfunc_C4();        // [45] 0x616B78
    virtual void vfunc_C8();        // [46] 0x616CE8
    virtual void vfunc_CC();        // [47] 0x6171A0
    virtual void vfunc_D0();        // [48] 0x616D68
    virtual void vfunc_D4();        // [49] 0x617384
    virtual void vfunc_D8();        // [50] 0x616FB8
    virtual void vfunc_DC();        // [51] 0x616AFC
    virtual void vfunc_E0();        // [52] 0x6173F8
    virtual void vfunc_E4();        // [53] 0x617310
    virtual void vfunc_E8();        // [54] 0x617658
    virtual void vfunc_EC();        // [55] 0x617860
    virtual void vfunc_F0();        // [56] 0x617DF8
    virtual void vfunc_F4();        // [57] 0x6170B8
    virtual void vfunc_F8();        // [58] 0x617478
    virtual void vfunc_FC();        // [59] 0x61729C
    virtual void vfunc_100();       // [60] 0x616C64
    virtual void vfunc_104();       // [61] 0x608654
    virtual void vfunc_108();       // [62] 0x617038
    virtual void vfunc_10C();       // [63] 0x6170AC
}; // size = 0x4

struct Unk63D224 : Unk63D224List, Unk63D224Handler {
    virtual ~Unk63D224();              // [2] 0x1353B8, [3] 0
    virtual s32 vfunc_00();            // [0] 0x612D4C: count
    virtual void* vfunc_04(s32 index); // [1] 0x612D54: list[index]
    virtual void vfunc_10(s32 arg);    // [4] 0x6089E8: sets unk_30, and unk_40 to 11
    virtual void vfunc_14(s32 arg);    // [5] 0x6089C8: sets unk_44 if arg is, and clears unk_30
    virtual void vfunc_10C();          // [67] 0, only its copy for the second base is left: sets unk_44

    /* 0x08 */ char unk_08[0x20];
    /* 0x28 */ void** list;
    /* 0x2C */ s32 count;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ char unk_34[0xC];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s8 unk_44;
};

#endif
