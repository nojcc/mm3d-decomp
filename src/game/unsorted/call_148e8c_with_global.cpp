/* armcc 5.04 b82 matched TU. */
/* FUN_00136bec (0x136BEC): calls FUN_00148e8c with the word at +0x9C of D_007B2700 and its five arguments. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk136BEC {
    /* 0x0 */ char unk_0[0x9C];
    /* 0x9C */ void* unk_9C;
} Unk136BEC;

extern "C" {

extern Unk136BEC D_007B2700;
void FUN_00148e8c(void* p, u32 a, u32 b, u32 c, u32 d, u32 e); // 0x148E8C

void FUN_00136bec(u32 a, u32 b, u32 c, u32 d, u32 e) {
    FUN_00148e8c(D_007B2700.unk_9C, a, b, c, d, e);
}
}
