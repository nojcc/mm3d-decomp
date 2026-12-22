/* armcc 5.04 b82 matched TU. */
/* FUN_005d88f4 (0x5D88F4): calls FUN_001d6f20 when its second argument is 2, then clears the word at +0x9C of its
 * third. Written from the game's code. */
#include "global.h"

typedef struct Unk63B520Node Unk63B520Node;

typedef struct Unk5D88F4 {
    /* 0x0 */ char unk_0[0x9C];
    /* 0x9C */ u32 unk_9C;
} Unk5D88F4;

extern "C" {

void FUN_001d6f20(Unk63B520Node* node); // 0x1D6F20

void FUN_005d88f4(Unk63B520Node* node, s32 arg1, Unk5D88F4* arg2) {
    if (arg1 == 2) {
        FUN_001d6f20(node);
    }
    arg2->unk_9C = 0;
}
}
