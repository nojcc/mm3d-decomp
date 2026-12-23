/* armcc 5.04 b82 matched TU. */
/* FUN_0040c900 (0x40C900): a scene command: sets the wind's direction and speed, and returns 1. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk40C900Cmd {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ s8 x;
    /* 0x5 */ s8 y;
    /* 0x6 */ s8 z;
    /* 0x7 */ u8 speed;
} Unk40C900Cmd;

extern "C" {

s32 FUN_0040c900(void* arg0, PlayState* play, Unk40C900Cmd* cmd) {
    s8 x = cmd->x;
    s8 y = cmd->y;
    s8 z = cmd->z;

    play->windDirection.x = x;
    play->windDirection.y = y;
    play->windDirection.z = z;
    play->windSpeed = cmd->speed;
    return 1;
}
}
