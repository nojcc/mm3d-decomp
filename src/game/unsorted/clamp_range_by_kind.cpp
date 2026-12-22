/* armcc 5.04 b82 matched TU. */
/* FUN_001226d4 (0x1226D4): stores a range by its kind: the lower end at least 40 or 36, the upper end at most 145.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk1226D4 {
    /* 0x0 */ s16 min[3];
    /* 0x6 */ s16 max[3];
    /* 0xC */ u8 kind;
} Unk1226D4;

extern "C" {

void FUN_001226d4(Unk1226D4* self, s32 min, s32 max) {
    if (max > 145) {
        max = 145;
    }
    switch (self->kind) {
        case 0:
            if (min < 40) {
                min = 40;
            }
            self->min[0] = min;
            self->max[0] = max;
            break;
        case 1:
            if (min < 36) {
                min = 36;
            }
            self->min[1] = min;
            self->max[1] = max;
            break;
        default:
            self->max[2] = max;
            break;
    }
}
}
