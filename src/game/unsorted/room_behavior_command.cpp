/* armcc 5.04 b82 matched TU. */
/* FUN_0043aa2c (0x43AA2C): takes a room's behavior from the scene command: its type, its lens mode and the bytes around
 * them. Written from the game's code. */
#include "global.h"

// A room behavior command, as mm's SCmdRoomBehavior.
typedef struct Unk43AA2CCmd {
    /* 0x0 */ u8 code;
    /* 0x1 */ u8 type;
    /* 0x2 */ u16 unk_2;
    /* 0x4 */ u32 data;
} Unk43AA2CCmd;

extern "C" {

s32 FUN_0043aa2c(void* arg0, PlayState* play, Unk43AA2CCmd* cmd) {
    play->roomType = cmd->type;
    play->roomEnvironmentType = cmd->data & 0xFF;
    play->lensMode = (cmd->data >> 8) & 1;
    play->msgCtx.unk_360 = (cmd->data >> 10) & 1;
    if ((cmd->data >> 11) & 1) {
        play->unk_C266 = cmd->data >> 24;
    } else {
        play->unk_C266 = 0;
    }
    play->unk_C268 = cmd->unk_2;
    play->unk_882A = (cmd->data >> 12) & 1;
    return true;
}
}
