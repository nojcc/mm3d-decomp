/* armcc 5.04 b82 matched TU. */
/* FUN_00126c74 (0x126C74): a destructor: the parts at +0x98, +0x84 and +0x38 after its base. Written from the
 * game's code. */
#include "global.h"
#include "grezzo/class_0063c128.h"

// A Unk63C128, whose destructor is inline here.
typedef struct Unk126C74Part {
    /* 0x00 */ const void* vtable;
    /* 0x04 */ char unk_04[0x10];
} Unk126C74Part;

struct Unk1353B8 {
    ~Unk1353B8(); // 0x1353B8

    /* 0x00 */ char unk_00[0x4C];
};

struct Unk126C74 {
    ~Unk126C74();

    /* 0x00 */ const void* vtable;
    /* 0x04 */ char unk_04[0x34];
    /* 0x38 */ Unk1353B8 unk_38;
    /* 0x84 */ Unk126C74Part unk_84;
    /* 0x98 */ Unk126C74Part unk_98;
};

extern "C" {
extern const char D_0063D48C[];
extern const char D_0063C128[];
}

Unk126C74::~Unk126C74() {
    vtable = D_0063D48C;
    FUN_001455c8((MessageMgr*)this);
    unk_98.vtable = D_0063C128;
    FUN_00125d3c((Unk63C128*)&unk_98);
    unk_84.vtable = D_0063C128;
    FUN_00125d3c((Unk63C128*)&unk_84);
}
