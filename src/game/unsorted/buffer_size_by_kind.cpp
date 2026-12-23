/* armcc 5.04 b82 matched TU. */
/* FUN_001d633c (0x1D633C): gives the size of its kind of buffer. Written from the game's code. */
#include "global.h"

struct Unk1D633C {
    u8 p[2];
    u8 unk_2;
    u8 unk_3;
};

extern "C" {

s32 FUN_001d633c(Unk1D633C* self) {
    s32 size = 0xCD78;

    switch (self->unk_3) {
        case 0:
            size = 0xDF0C;
            break;
        case 1:
            size = 0xD930;
            break;
        case 2:
            size = FUN_001d9918() ? 0x30BB0 : 0x37140;
            break;
    }
    switch (self->unk_2) {
        case 0:
            size += 1500;
            break;
        case 1:
            size += 10000;
            break;
    }
    return size;
}
}
