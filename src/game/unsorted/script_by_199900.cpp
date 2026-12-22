/* armcc 5.04 b82 matched TU. */
/* FUN_0061295c (0x61295C): the script of the text for what FUN_00199900 returns: 0x6761 for 0 and 1, 0x1401 for 2,
 * 0x6760 for 3, else 0. Written from the game's code. */
#include "global.h"

typedef struct Unk61295C {
    /* 0x00 */ char unk_00[0x48];
    /* 0x48 */ Unk199900* unk_48;
} Unk61295C;

extern "C" {

s32 FUN_0061295c(Unk61295C* self) {
    switch (FUN_00199900(self->unk_48)) {
        case 0:
            return 0x6761;
        case 1:
            return 0x6761;
        case 2:
            return 0x1401;
        case 3:
            return 0x6760;
    }
    return 0;
}
}
