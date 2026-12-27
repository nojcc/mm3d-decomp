/* RVCT 4.1 b1049 matched TU. */
/* Values the sound library reads from its files: FUN_001cbff8 (0x1CBFF8) keeps a wave's encoding of 0 or 1 and gives 3
 * for any other, FUN_0060cd9c (0x60CD9C) says whether a stream file's version is at most 2.1.0.0, and FUN_0060ea84
 * (0x60EA84) whether the low byte of a table's entry 4 is set. Written from the game's code. */
#include "sdk/sound_archive.h"

struct Unk60CD9CHeader {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u32 version;
};

typedef struct Unk60EA84 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 unk_4;
} Unk60EA84;

extern "C" {

s32 FUN_001cbff8(s32 encoding) {
    if (encoding == 0 || encoding == 1) {
        return encoding;
    }
    return 3;
}

#ifdef NON_MATCHING
// 4 words off. It matches with the version read through a getter that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
bool FUN_0060cd9c(Unk1CDC1C* self) {
    return ((Unk60CD9CHeader*)self->unk_0)->version <= 0x2010000;
}
#endif

bool FUN_0060ea84(Unk60EA84* self) {
    u32 value;

    if (!FUN_001bd83c(&self->unk_4, &value, 4)) {
        return false;
    }
    return (u8)value != 0;
}
}
