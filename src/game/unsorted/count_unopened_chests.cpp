/* armcc 5.04 b82 matched TU. */
/* FUN_005bfb38 (0x5BFB38): counts the map's chests whose switch is not set. Written from the game's code. */
#include "global.h"

struct Unk76F924Entry {
    s32 unk_00;
    s32 unk_04;
    char unk_08[0x26];
    u8 flag;
    char p[5];
};
struct Unk770124 {
    char p[0x12];
    s16 count;
};
struct Unk76F924 {
    Unk76F924Entry entries[39];
    char p[0x800 - 39 * 0x34];
    Unk770124 unk_800;
};

extern "C" {

s32 FUN_005bfb38(PlayState* play) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < D_0076F924.unk_800.count; i++) {
        if (D_0076F924.entries[i].unk_04 != 0 && !Flags_GetSwitch(play, D_0076F924.entries[i].flag)) {
            count++;
        }
    }
    return count;
}
}
