/* RVCT 4.1 b1049 matched TU. */
/* FUN_0060ccc8 (0x60CCC8; include/sdk/sound_archive.h): copies a wave file's information out. Its own unit, as
 * src/sound/wave_reader.cpp calls it out of line. Written from the game's code. */
#include "sdk/sound_archive.h"

extern "C" {

s32 FUN_0060ccc8(Unk1CDC1C* self, Unk1D1DE4Data* out) {
    *out = *FUN_001d1de4((Unk1D1DCC*)self->unk_4).data;
    return 1;
}
}
