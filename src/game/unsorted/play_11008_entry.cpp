/* FUN_0060a214 (0x60A214): the address of entry index (an s16; 0x2594 bytes each) of the array PlayState's
 * pointer at +0x11008 holds (callers 0x3C1DA4, 0x44A34C and 0x493AB8). FUN_0017ff28 (0x17FF28) reads bit 2 of an
 * entry's last byte (Play_Update and Play_Draw call it). FUN_00493d24 (0x493D24), a virtual table's slot, frees the
 * entries (FUN_0060a234). Written from the game's code: no zeldaret counterpart. */
#include "global.h"
#include "unk_60a214.h"

extern "C" Unk60A214* FUN_0060a214(PlayState* play, s16 index) {
    return &play->unk_11008[index];
}

extern "C" u32 FUN_0017ff28(Unk60A214* entry) {
    return (entry->unk_2593 >> 2) & 1;
}

extern "C" void FUN_00493d24(PlayState* play) {
    FUN_0060a234(play);
}
