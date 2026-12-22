/* armcc 5.04 b82 matched TU. */
/* FUN_0015a91c (0x15A91C): returns 0xA000 times the word at +0x10 of what FUN_0016a2b0 reads for its second argument,
 * or 0. Written from the game's code. */
#include "global.h"

typedef struct Unk15A91CInfo {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ u32 count;
    /* 0x14 */ char unk_14[0xC];
} Unk15A91CInfo;

extern "C" {

s32 FUN_0016a2b0(void* arg, Unk15A91CInfo* out); // 0x16A2B0

u32 FUN_0015a91c(void* self, void* arg) {
    Unk15A91CInfo info;
    u32 count = 0;

    if (FUN_0016a2b0(arg, &info)) {
        count = info.count;
    }
    return count * 0xA000;
}
}
