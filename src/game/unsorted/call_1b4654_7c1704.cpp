/* armcc 5.04 b82 matched TU. */
/* FUN_0016296c (0x16296C): calls FUN_001b4654 on D_007C1704 with its three arguments. Written from the game's code. */
#include "global.h"

typedef struct Unk1B4654 Unk1B4654;

extern "C" {

extern char D_007C1704;
void FUN_001b4654(Unk1B4654* self, s32 index, s32* a, s32* b); // 0x1B4654

void FUN_0016296c(s32 index, s32* a, s32* b) {
    FUN_001b4654((Unk1B4654*)&D_007C1704, index, a, b);
}
}
