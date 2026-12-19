/* armcc 5.04 b82 matched TU. */
/* The element class of the array at 0x79CEC0 (0x204 bytes each, built by FUN_00241c94 through
 * FUN_00100394). No assert string names the file and no zeldaret counterpart, so the names are
 * placeholders. The constructor clears the fields, then calls the out-of-line release
 * (0x1C449C), which frees the two resources at +0x1F8 and +0x1FC. */
#include "global.h"

class Unk79CEC0 {
  public:
    Unk79CEC0();
    void FUN_001c449c();

    /* 0x000 */ void* unk_000;
    /* 0x004 */ char unk_004[0x1DC];
    /* 0x1E0 */ void* unk_1E0;
    /* 0x1E4 */ void* unk_1E4;
    /* 0x1E8 */ void* unk_1E8;
    /* 0x1EC */ void* unk_1EC;
    /* 0x1F0 */ void* unk_1F0;
    /* 0x1F4 */ char unk_1F4[0x4];
    /* 0x1F8 */ void* unk_1F8;
    /* 0x1FC */ void* unk_1FC;
    /* 0x200 */ char unk_200[0x4];
}; // size = 0x204

Unk79CEC0::Unk79CEC0() {
    unk_000 = NULL;
    unk_1E0 = NULL;
    unk_1E4 = NULL;
    unk_1E8 = NULL;
    unk_1EC = NULL;
    FUN_001c449c();
}
