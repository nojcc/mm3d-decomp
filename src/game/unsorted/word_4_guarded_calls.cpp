/* armcc 5.04 b82 matched TU. */
/* A wave file's reader behind a test that it is open: each returns 0 when the reader at +4 has no file, and otherwise
 *   FUN_0060cc2c (0x60CC2C)   runs FUN_0060ccc8 on it with the argument and returns 1
 *   FUN_0060cc50 (0x60CC50)   returns the count of the table that FUN_001d1dfc finds
 *   FUN_0060cc74 (0x60CC74)   runs FUN_0060cdbc on it with the arguments and returns 1
 * Written from the game's code. */
#include "sdk/sound_archive.h"

struct Unk60CC2C {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk1CDC1C reader;
};

extern "C" {

s32 FUN_0060cc2c(Unk60CC2C* self, void* out) {
    if (self->reader.unk_0 == NULL) {
        return 0;
    }
    FUN_0060ccc8(&self->reader, out);
    return 1;
}

u32 FUN_0060cc50(Unk60CC2C* self) {
    if (self->reader.unk_0 == NULL) {
        return 0;
    }
    return FUN_001d1dfc(self->reader.unk_4)->count;
}

s32 FUN_0060cc74(Unk60CC2C* self, Unk1CDC1CInfo* info, Unk1CDC1CLoop* loop, u32 index) {
    if (self->reader.unk_0 == NULL) {
        return 0;
    }
    FUN_0060cdbc(&self->reader, info, loop, index);
    return 1;
}
}
