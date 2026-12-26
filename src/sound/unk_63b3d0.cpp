/* RVCT 4.1 b1049 matched TU. */
/* The stream that reads a wave through another (Unk63B3D0 in include/sound/archive_stream.h): its constructor
 * (0x5D56D8), slot 21 (0x60C2CC), and FUN_005d54f0 (0x5D54F0), which sets unk_18 and unk_1C and resets unk_20 and
 * unk_24 to -1. Slot 0 is not defined here, so this file does not emit the vtable. No assert string names the file.
 * Written from the game's code. */
#include "sound/archive_stream.h"

Unk63B3D0::Unk63B3D0(Unk63B3D0Base* stream) : unk_14(stream), unk_18(0), unk_1C(0), unk_20(-1), unk_24(-1) {
    unk_04 = 1;
}

s32 Unk63B3D0::vfunc_54() {
    if (unk_18 != 0 && unk_1C != 0) {
        return unk_24;
    }
    return unk_14->vfunc_54();
}

void FUN_005d54f0(Unk63B3D0* self, s32 arg1, s32 arg2) {
    self->unk_18 = arg1;
    self->unk_1C = arg2;
    self->unk_20 = -1;
    self->unk_24 = -1;
}
