// Message elements (docs/message.md: an element calls the method of its control code on the printer). Each has
// its own vtable: an empty destructor in slot 0 (slot 1, the deleting one, is 0), a slot 2 that returns 0 (the
// length of its text, for a run of characters), slot 3
// at 0, and in slot 4 a call of one MessagePrinter method with the element's argument. No assert string names the
// file or the classes, so the names are placeholders, by vtable address point. Their destructors (the key
// functions) are not defined, so no file emits their vtables.
#ifndef MM3D_MESSAGE_ELEMENTS_H
#define MM3D_MESSAGE_ELEMENTS_H

#include "global.h"
#include "grezzo/unk_encoding.h"

struct UnkMessageElement {
    virtual ~UnkMessageElement();
    virtual s32 vfunc_08();
    virtual void vfunc_0C();
    virtual bool vfunc_10(MessagePrinter* printer); // applies the element
};

struct Unk63CF98 : UnkMessageElement {
    Unk63CF98() {
        arg = 0;
    }
    virtual ~Unk63CF98();                           // [0] 0x603C3C
    virtual s32 vfunc_08();                         // [2] 0x6127EC
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x6127C8

    /* 0x4 */ u32 arg;
}; // size = 0x8

struct Unk63D06C : UnkMessageElement {
    Unk63D06C() {
    }
    virtual ~Unk63D06C();                           // [0] 0x60408C
    virtual s32 vfunc_08();                         // [2] 0x6129FC
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x6129E0
}; // size = 0x4

struct Unk63D088 : UnkMessageElement {
    Unk63D088() {
    }
    virtual ~Unk63D088();                           // [0] 0x604090
    virtual s32 vfunc_08();                         // [2] 0x612A28
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x612A04

    /* 0x4 */ s8 arg;
}; // size = 0x8

struct Unk63D0A4 : UnkMessageElement {
    Unk63D0A4() {
        arg = 0;
    }
    virtual ~Unk63D0A4();                           // [0] 0x604094
    virtual s32 vfunc_08();                         // [2] 0x612A54
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x612A30

    /* 0x4 */ u32 arg;
}; // size = 0x8

struct Unk63D0D8 : UnkMessageElement {
    Unk63D0D8() {
        arg = 11;
    }
    virtual ~Unk63D0D8();                           // [0] 0x604098
    virtual s32 vfunc_08();                         // [2] 0x612AD8
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x612AB4

    /* 0x4 */ u32 arg;
}; // size = 0x8

struct Unk63D184 : UnkMessageElement {
    Unk63D184() {
        arg = 3;
    }
    virtual ~Unk63D184();                           // [0] 0x607618
    virtual s32 vfunc_08();                         // [2] 0x612B04
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x612AE0

    /* 0x4 */ u32 arg;
}; // size = 0x8

struct Unk63D444 : UnkMessageElement {
    Unk63D444() {
        arg = 2;
    }
    virtual ~Unk63D444();                           // [0] 0x608BD8
    virtual s32 vfunc_08();                         // [2] 0x612D84
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x612D60

    /* 0x4 */ u32 arg;
}; // size = 0x8

struct Unk63D470 : UnkMessageElement {
    Unk63D470() {
    }
    virtual ~Unk63D470();                           // [0] 0x608BDC
    virtual s32 vfunc_08();                         // [2] 0x612DA8
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x612D8C
}; // size = 0x4

struct Unk63D500 : UnkMessageElement {
    Unk63D500() {
    }
    virtual ~Unk63D500();                           // [0] 0x608C40
    virtual s32 vfunc_08();                         // [2] 0x613434
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x613418
}; // size = 0x4

// A run of plain characters.
struct Unk63D51C : UnkMessageElement {
    Unk63D51C() {
        text.encoding = NULL;
        text.data = NULL;
        text.size = 0;
        length = 0;
    }
    virtual ~Unk63D51C();                           // [0] 0x608C44
    virtual s32 vfunc_08();                         // [2] 0x6134B8: length
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x61343C

    /* 0x04 */ UnkEncodedString text;
    /* 0x10 */ s32 length; // FUN_00613968's count of text (0x60874C)
}; // size = 0x14

struct Unk63D538 : UnkMessageElement {
    Unk63D538() {
        arg = 0;
    }
    virtual ~Unk63D538();                           // [0] 0x608C48
    virtual s32 vfunc_08();                         // [2] 0x6134E4
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x6134C0

    /* 0x4 */ s8 arg;
}; // size = 0x8

// Code 0x28.
struct Unk63D554 : UnkMessageElement {
    Unk63D554() {
    }
    virtual ~Unk63D554();                           // [0] 0x608C4C
    virtual s32 vfunc_08();                         // [2] 0x613508
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x6134EC

    /* 0x4 */ s32 unk_4; // not set where it is made
}; // size = 0x8

struct Unk63D608 : UnkMessageElement {
    Unk63D608() {
    }
    virtual ~Unk63D608();                           // [0] 0x608C50
    virtual s32 vfunc_08();                         // [2] 0x61354C
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x613530
}; // size = 0x4

struct Unk63D63C : UnkMessageElement {
    Unk63D63C() {
    }
    virtual ~Unk63D63C();                           // [0] 0x608C98
    virtual s32 vfunc_08();                         // [2] 0x6135E0
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x6135C4
}; // size = 0x4

struct Unk63D658 : UnkMessageElement {
    Unk63D658() {
    }
    virtual ~Unk63D658();                           // [0] 0x608C9C
    virtual s32 vfunc_08();                         // [2] 0x613604
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x6135E8

    /* 0x04 */ UnkEncodedString text;
    /* 0x10 */ s32 unk_10; // not set where it is made
}; // size = 0x14

// Code 0x27.
struct Unk63D674 : UnkMessageElement {
    Unk63D674() {
    }
    virtual ~Unk63D674();                           // [0] 0x608CA0
    virtual s32 vfunc_08();                         // [2] 0x613628
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x61360C

    /* 0x4 */ s32 unk_4; // not set where it is made
}; // size = 0x8

struct Unk63D690 : UnkMessageElement {
    Unk63D690() {
    }
    virtual ~Unk63D690();                           // [0] 0x608CA4
    virtual s32 vfunc_08();                         // [2] 0x61364C
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x613630
}; // size = 0x4

struct Unk63D6AC : UnkMessageElement {
    Unk63D6AC() {
        arg = 0;
    }
    virtual ~Unk63D6AC();                           // [0] 0x608CA8
    virtual s32 vfunc_08();                         // [2] 0x613678
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x613654

    /* 0x4 */ u32 arg;
}; // size = 0x8

struct Unk63D6C8 : UnkMessageElement {
    Unk63D6C8() {
        text.encoding = NULL;
        text.data = NULL;
        text.size = 0;
    }
    virtual ~Unk63D6C8();                           // [0] 0x608CAC
    virtual s32 vfunc_08();                         // [2] 0x6136A4
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x613680

    /* 0x4 */ UnkEncodedString text; // copied in whole at 0x6086FC
}; // size = 0x10

// Code 0x29.
struct Unk63D6E4 : UnkMessageElement {
    Unk63D6E4() {
        frames = 0;
        arg = 0;
    }
    virtual ~Unk63D6E4();                           // [0] 0x608CB0
    virtual s32 vfunc_08();                         // [2] 0x6136D4
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x6136AC

    /* 0x4 */ s32 frames;
    /* 0x8 */ s8 arg;
}; // size = 0xC

struct Unk63D700 : UnkMessageElement {
    Unk63D700() {
    }
    virtual ~Unk63D700();                           // [0] 0x608D00
    virtual s32 vfunc_08();                         // [2] 0x6136F8
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x6136DC
}; // size = 0x4

struct Unk63D71C : UnkMessageElement {
    Unk63D71C() {
    }
    virtual ~Unk63D71C();                           // [0] 0x608D78
    virtual s32 vfunc_08();                         // [2] 0x61371C
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x613700

    /* 0x04 */ UnkEncodedString text;
    /* 0x10 */ s32 unk_10; // not set where it is made
}; // size = 0x14

struct Unk63D738 : UnkMessageElement {
    Unk63D738() {
    }
    virtual ~Unk63D738();                           // [0] 0x608D7C
    virtual s32 vfunc_08();                         // [2] 0x613740
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x613724
}; // size = 0x4

struct Unk63D754 : UnkMessageElement {
    Unk63D754() {
    }
    virtual ~Unk63D754();                           // [0] 0x608D80
    virtual s32 vfunc_08();                         // [2] 0x613764
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x613748
}; // size = 0x4

struct Unk63D770 : UnkMessageElement {
    Unk63D770() {
        arg = 100;
    }
    virtual ~Unk63D770();                           // [0] 0x608D84
    virtual s32 vfunc_08();                         // [2] 0x613790
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x61376C

    /* 0x4 */ u32 arg;
}; // size = 0x8

struct Unk63D78C : UnkMessageElement {
    Unk63D78C() {
    }
    virtual ~Unk63D78C();                           // [0] 0x6091F8
    virtual s32 vfunc_08();                         // [2] 0x6137B4
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x613798
}; // size = 0x4

struct Unk63D7A8 : UnkMessageElement {
    Unk63D7A8() {
    }
    virtual ~Unk63D7A8();                           // [0] 0x609468
    virtual s32 vfunc_08();                         // [2] 0x6137D8
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x6137BC
}; // size = 0x4

struct Unk63D7C4 : UnkMessageElement {
    Unk63D7C4() {
    }
    virtual ~Unk63D7C4();                           // [0] 0x6094D8
    virtual s32 vfunc_08();                         // [2] 0x6137FC
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x6137E0
}; // size = 0x4

struct Unk63D7E0 : UnkMessageElement {
    Unk63D7E0() {
    }
    virtual ~Unk63D7E0();                           // [0] 0x6094DC
    virtual s32 vfunc_08();                         // [2] 0x613898
    virtual bool vfunc_10(MessagePrinter* printer); // [4] 0x61387C
}; // size = 0x4

#endif
