/* armcc 5.04 b82 matched TU. */
/* FUN_0048ae18 (0x48AE18): sets the cutscene's data up and starts it. Written from the game's code. */
#include "global.h"

struct Unk48AE18Data {
    u32 off;
};
struct Unk48AE18Cmd {
    u16 a;
    u16 flags;
    Unk48AE18Data* data;
};
typedef struct Unk48AE18P {
    /* 0x0000 */ char unk_0000[0xCCA4];
    /* 0xCCA4 */ s32 unk_CCA4;
} Unk48AE18P;

extern "C" {

bool FUN_0048ae18(u32 base, Unk48AE18P* play, Unk48AE18Cmd* cmd) {
    if (!(cmd->flags & 1)) {
        cmd->data = (Unk48AE18Data*)((u32)cmd->data + base);
        cmd->data->off += base;
        cmd->flags |= 1;
    }
    FUN_002ea760(play);
    if (play->unk_CCA4 != 0) {
        FUN_00464968(play, cmd->data);
    } else {
        FUN_0032d658(play, cmd->data);
    }
    return true;
}
}
