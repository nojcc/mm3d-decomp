/* armcc 5.04 b82 matched TU. */
/* FUN_004c6c64 (0x4C6C64): calls FUN_001d2ec8 with its arguments, FUN_0049199c and 0, sets bit 29 of the word at
 * +0x11DB0 of the play state and clears its word at +0x144. Written from the game's code. */
#include "global.h"

typedef struct Unk4C6C64 {
    /* 0x0 */ char unk_0[0x144];
    /* 0x144 */ u32 unk_144;
    /* 0x148 */ char unk_148[0x11C68];
    /* 0x11DB0 */ u32 unk_11DB0;
} Unk4C6C64;

extern "C" {

void FUN_001d2ec8(void* a, void* b, void* c, int d); // 0x1D2EC8
void FUN_0049199c(void);                             // 0x49199C

void FUN_004c6c64(void* self, Unk4C6C64* play) {
    FUN_001d2ec8(self, play, (void*)FUN_0049199c, 0);
    play->unk_11DB0 |= 0x20000000;
    play->unk_144 = 0;
}
}
