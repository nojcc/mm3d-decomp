/* armcc 5.04 b82 matched TU. */
/* FUN_005e1a20: fills entry `index` of the draw description's (Unk79CEC0Desc) 8-byte entries at +0x148 (two u8, an
 * s16, an f32) and sets a flag byte for it: +0x143 for entry 0, +0x144 for entry 1, +0x147 for entries 2 to 4; called
 * from 0x3C5F64 and 0x59D220, which fill entries 0 to 5. Written from the game's code; no assert string names the
 * file. */
#include "unk_79cec0.h"

extern "C" void FUN_005e1a20(Unk79CEC0Desc* self, s32 index, u8 arg2, u8 arg3, s16 arg4, f32 arg5) {
    self->unk_148[index].unk_0 = arg2;
    self->unk_148[index].unk_1 = arg3;
    self->unk_148[index].unk_2 = arg4;
    self->unk_148[index].unk_4 = arg5;

    switch (index) {
        case 0:
            self->unk_143 = 1;
            break;
        case 1:
            self->unk_144 = 1;
            break;
        case 2:
        case 3:
        case 4:
            self->unk_147 = 1;
            break;
    }
}
