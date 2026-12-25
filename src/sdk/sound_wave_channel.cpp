/* RVCT 4.1 b1049 matched TU. */
/* FUN_001cdc1c (0x1CDC1C) and FUN_0060cdbc (0x60CDBC): copy the two records of a wave's channel, the block of type
 * 0x300 that its table leads to, and return whether there is one. The second record is 6 bytes, so armcc copies it with
 * its own helper, __ARM_common_memcpy4_6 (0x22A010). No assert string names the file, so the name is a placeholder.
 * Written from the game's code. */
#include "sdk/sound_archive.h"

extern "C" {

bool FUN_001cdc1c(Unk1CDC1C* self, Unk1CDC1CInfo* info, Unk1CDC1CLoop* loop, u32 index) {
    Unk1D1DCCRef ref = FUN_001d1dcc(FUN_001d1e18(FUN_001d1dfc(self->unk_4), index));

    if (ref.data == NULL) {
        return false;
    }
    *info = ref.data->info;
    *loop = ref.data->loop;
    return true;
}

bool FUN_0060cdbc(Unk1CDC1C* self, Unk1CDC1CInfo* info, Unk1CDC1CLoop* loop, u32 index) {
    Unk1D1DCCRef ref = FUN_001d1dcc(FUN_001d1e18(FUN_001d1dfc(self->unk_4), index));

    if (ref.data == NULL) {
        return false;
    }
    *info = ref.data->info;
    *loop = ref.data->loop;
    return true;
}
}
