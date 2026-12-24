/* armcc 5.04 b82 matched TU. */
/* FUN_00469248 (0x469248): a scene command: keeps its byte at +0xC530 of the play state and marks the entrance's
 * region as visited. Written from the game's code. */
#include "global.h"

typedef struct Unk469248 {
    /* 0x00 */ char unk_00[0x1];
    /* 0x01 */ u8 unk_01;
} Unk469248;

extern "C" {

s32 FUN_00469248(void* arg0, PlayState* play, Unk469248* cmd) {
    play->unk_C530[0] = cmd->unk_01;
    gCommonData.save.regionsVisited |= gBitFlags[FUN_00595e70(play, gCommonData.entrance >> 9)];
    return 1;
}
}
