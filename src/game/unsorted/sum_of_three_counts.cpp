/* armcc 5.04 b82 matched TU. */
/* FUN_001552b4 (0x1552B4): 44 times the sum of three counts, or 0 when there are none. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk1552B4Info {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ char unk_0C[0x8];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ char unk_18[0x8];
} Unk1552B4Info;

extern "C" {

s32 FUN_001552b4(void* self, void* arg1) {
    Unk1552B4Info info;
    s32 count = 0;

    if (FUN_0016a2b0(arg1, (struct Unk15A91CInfo*)&info) != 0) {
        count = info.unk_00;
        count += info.unk_08;
        count += info.unk_14;
    }
    return count * 44;
}
}
