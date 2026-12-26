/* RVCT 4.1 b1049 matched TU. */
/* What plays a channel (Unk5D60F8 in include/sound/track.h). Each setter stores its value and marks it as changed in
 * the halfword at +0x20, when it is another value:
 *   FUN_005d61cc (0x5D61CC)   the byte at +0x2C
 *   FUN_005d61ec (0x5D61EC)   the byte at +0x2D
 *   FUN_005d62c4 (0x5D62C4)   whether it is paused
 * FUN_005d6260 (0x5D6260) sets the output mode of each of its voices, FUN_005d62e4 (0x5D62E4) starts it, and
 * FUN_001cc504 (0x1CC504) passes a byte on to each voice and keeps it. Written from the game's code. */
#include "sound/track.h"

extern "C" {

void FUN_005d61cc(Unk5D60F8* self, u8 value) {
    if (self->unk_2C != value) {
        self->unk_2C = value;
        self->unk_20 |= 8;
    }
}

void FUN_005d61ec(Unk5D60F8* self, u8 value) {
    if (self->unk_2D != value) {
        self->unk_2D = value;
        self->unk_20 |= 8;
    }
}

void FUN_005d6260(Unk5D60F8* self, s32 mode) {
    for (s32 i = 0; i < self->count; i++) {
        if (self->voices[i] != NULL) {
            s32 value = 0;

            switch (mode) {
                case 0:
                    break;
                case 1:
                    value = 1;
                    break;
                case 2:
                    value = 2;
                    break;
            }
            FUN_005c7760(self->voices[i], value);
        }
    }
}

void FUN_005d62c4(Unk5D60F8* self, s8 flag) {
    if (self->unk_17 != flag) {
        self->unk_17 = flag;
        self->unk_20 |= 2;
    }
}

void FUN_005d62e4(Unk5D60F8* self) {
    self->unk_15 = true;
    self->unk_17 = false;
    self->unk_20 |= 1;
}

void FUN_001cc504(Unk5D60F8* self, s8 value) {
    for (s32 i = 0; i < self->count; i++) {
        if (self->voices[i] != NULL) {
            FUN_001d6854(self->voices[i], value);
        }
    }
    self->unk_23 = value;
}
}
