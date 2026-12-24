/* armcc 5.04 b82 matched TU. */
/* FUN_0048ae98 (0x48AE98): a scene command: stores its word and a byte in the play state, and passes another byte
 * to FUN_00407310 when no sequence is kept or 0x1000057 plays. Written from the game's code. */
#include "global.h"

typedef struct Unk48AE98 {
    /* 0x0 */ u8 code;
    /* 0x1 */ u8 data1;
    /* 0x2 */ u8 unk_2;
    /* 0x4 */ u32 data2;
} Unk48AE98;

extern "C" {

s32 FUN_0048ae98(void* arg0, PlayState* play, Unk48AE98* cmd) {
    play->unk_0A80 = cmd->data2;
    play->unk_0A84 = cmd->unk_2;
    if (gCommonData.seqId == 255 || FUN_0018eab8(0) == 0x1000057) {
        FUN_00407310(cmd->data1);
    }
    return true;
}
}
