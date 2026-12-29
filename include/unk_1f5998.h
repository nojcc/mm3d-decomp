// A room's models: FUN_001f5998 (0x1F5998) stores a byte in each and FUN_00170450 (0x170450) gives their materials an
// object. Both take the room context, which starts at PlayState's roomNum.
#ifndef MM3D_UNK_1F5998_H
#define MM3D_UNK_1F5998_H

#include "types.h"

struct Unk1F5998Target {
    /* 0x00 */ char unk_00[0xD0];
    /* 0xD0 */ u8 unk_D0;
};

struct Unk1F5998Entry {
    /* 0x00 */ Unk1F5998Target* target;
    /* 0x04 */ char unk_04[0x40];
}; // size = 0x44

struct Unk1F5998 {
    /* 0x00 */ char unk_00[0x7];
    /* 0x07 */ u8 count;
    /* 0x08 */ char unk_08[0x10];
    /* 0x18 */ Unk1F5998Entry entries[1];
};

#endif
