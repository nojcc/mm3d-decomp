/* RVCT 4.1 b1049 matched TU. */
/* FUN_005d5d50 (0x5D5D50; include/sound/wave_reader.h): reads two halfwords for each channel, those of one block, into
 * the buffer at 0x7C9320 and gives them to the caller. The names are placeholders. Written from the game's code. */
#include "sound/wave_reader.h"

static u16 D_007C9320[16] __attribute__((aligned(32)));

static inline u32 GetBlockOffset(u32 start, u32 blockSize, s32 block) {
    start += blockSize * block;
    return start;
}

extern "C" bool FUN_005d5d50(Unk60CC2C* self, u16* first, u16* second, s32 block, s32 channelCount) {
    s32 offset = GetBlockOffset(self->unk_C, channelCount * (2 * sizeof(u16)), block) + 8;

    self->file->vfunc_40(offset, 0);
    if (self->file->vfunc_24(D_007C9320, sizeof(D_007C9320)) != sizeof(D_007C9320)) {
        return false;
    }
    for (s32 i = 0; i < channelCount; i++) {
        first[i] = D_007C9320[i * 2];
        second[i] = D_007C9320[i * 2 + 1];
    }
    return true;
}
