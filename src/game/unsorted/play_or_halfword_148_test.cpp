/* armcc 5.04 b82 matched TU. */
/* FUN_00175ae0 (0x175AE0): returns whether FUN_001cf004 says so for the play state, or FUN_00183510 does for its
 * halfword at +0x148. Written from the game's code. */
#include "global.h"

typedef struct Unk175AE0 {
    /* 0x0 */ char unk_0[0x148];
    /* 0x148 */ u16 unk_148;
} Unk175AE0;

extern "C" {

s32 FUN_00183510(u16 id); // 0x183510

s32 FUN_00175ae0(Unk175AE0* play) {
    return FUN_001cf004((PlayState*)play) || FUN_00183510(play->unk_148);
}
}
