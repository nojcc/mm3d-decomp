// A room's models: FUN_001f5998 (0x1F5998) stores a byte in each and FUN_00170450 (0x170450) gives their materials an
// object. Both take the room context, which starts at PlayState's roomNum.
#ifndef MM3D_UNK_1F5998_H
#define MM3D_UNK_1F5998_H

#include "types.h"

// One of the two rooms of the room context.
typedef struct Unk171C44Room {
    /* 0x00 */ char unk_00[0x7];
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ char unk_08[0x18];
    /* 0x20 */ char anims[0x44];
} Unk171C44Room; // size = 0x64

// The room context as FUN_00169b44 clears it.
typedef struct Unk169B44RoomCtx {
    /* 0x00 */ Unk171C44Room curRoom;
    /* 0x64 */ Unk171C44Room prevRoom;
    /* 0xC8 */ void* unk_C8[2];          // models: FUN_001ee4b4 deletes them
    /* 0xD0 */ struct Unk639D78* unk_D0; // a file request
    /* 0xD4 */ char unk_D4[0x10];
    /* 0xE4 */ u8 unk_E4;
    /* 0xE5 */ u8 unk_E5;
} Unk169B44RoomCtx;

extern "C" {
void FUN_00169b44(struct PlayState* play, Unk169B44RoomCtx* roomCtx); // 0x169B44
void FUN_0022e1d4(struct PlayState* play, Unk171C44Room* room);       // 0x22E1D4
}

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
