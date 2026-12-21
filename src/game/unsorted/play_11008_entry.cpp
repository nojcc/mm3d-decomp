/* FUN_0060a214 (0x60A214): the address of entry index (an s16; 0x2594 bytes each) of the array PlayState's
 * pointer at +0x11008 holds (callers 0x3C1DA4, 0x44A34C and 0x493AB8). FUN_0017ff28 (0x17FF28) reads bit 2 of an
 * entry's last byte (Play_Update and Play_Draw call it). Written from the game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk60A214 {
    /* 0x0000 */ char unk_0000[0x2593];
    /* 0x2593 */ u8 unk_2593_0 : 2;
    /* 0x2593 */ u8 unk_2593_2 : 1;
}; // size = 0x2594

extern "C" Unk60A214* FUN_0060a214(PlayState* play, s16 index) {
    return &play->unk_11008[index];
}

extern "C" u32 FUN_0017ff28(Unk60A214* entry) {
    return entry->unk_2593_2;
}
