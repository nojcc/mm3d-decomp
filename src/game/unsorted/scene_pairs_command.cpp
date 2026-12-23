/* armcc 5.04 b82 matched TU. */
/* FUN_0043a984 (0x43A984): sets a list of pairs from a scene command, and points the pairs into the scene once. Written
 * from the game's code. */
#include "global.h"

struct Unk43A984Entry {
    u32 start;
    u32 end;
};
struct Unk43A984Cmd {
    u8 code;
    u8 count;
    u16 flags;
    u32 offset;
};
struct Unk43A984 {
    char p[0x2428];
    u8 count;
    char p2[0x2698 - 0x2429];
    Unk43A984Entry* list;
};

extern "C" {

s32 FUN_0043a984(char* scene, Unk43A984* play, Unk43A984Cmd* cmd) {
    s32 i;
    play->count = cmd->count;
    u32 offset = cmd->offset;
    play->list = (Unk43A984Entry*)&scene[offset];
    if (!(cmd->flags & 1)) {
        for (i = 0; i < play->count; i++) {
            play->list[i].start += (u32)scene;
        }
        cmd->flags |= 1;
    }
    return true;
}
}
