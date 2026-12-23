/* armcc 5.04 b82 matched TU. */
/* FUN_00160bc4 (0x160BC4): runs a list of commands up to one of kind 0x14. FUN_0014d700 (0x14D700): runs a list of
 * commands up to one of kind 0x14, counting how deep it is. Written from the game's code. */
#include "global.h"

struct Unk160BC4Cmd {
    u8 kind;
    char unk_1[7];
};
struct Unk14D700 {
    char p[0xCCA4];
    s32 depth;
};
static inline s32 Run(void* arg0, void* arg1, Unk160BC4Cmd* cmd) {
    u32 kind;

    while (true) {
        kind = cmd->kind;
        if (kind == 0x14) {
            break;
        }
        if (kind < 32) {
            if (!D_00692758[kind](arg0, arg1, cmd)) {
                return false;
            }
        }
        cmd++;
    }
    return true;
}

extern "C" {

s32 FUN_00160bc4(void* arg0, void* arg1, Unk160BC4Cmd* cmd) {
    u32 kind;

    while (true) {
        kind = cmd->kind;
        if (kind == 0x14) {
            break;
        }
        if (kind < 32) {
            if (!D_00692758[kind](arg0, arg1, cmd)) {
                return false;
            }
        }
        cmd++;
    }
    return true;
}

s32 FUN_0014d700(void* arg0, Unk14D700* arg1, Unk160BC4Cmd* cmd) {
    s32 result;

    arg1->depth++;
    result = Run(arg0, arg1, cmd);
    arg1->depth--;
    return result;
}
}
