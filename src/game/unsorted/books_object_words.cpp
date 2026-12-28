/* armcc 5.04 b82 matched TU. */
/* FUN_00611c6c (0x611C6C), FUN_00611c78 (0x611C78) and FUN_00611c84 (0x611C84): the words at +0x246C, +0x2474 and
 * +0x2478 of FUN_00169074's object (include/grezzo/class_0063c7e4.h). Written from the game's code. */
#include "grezzo/class_0063c7e4.h"

extern "C" {

s32 FUN_00611c6c(Unk63C7E4* self) {
    return self->unk_246C;
}

s32 FUN_00611c78(Unk63C7E4* self) {
    return self->unk_2474;
}

s32 FUN_00611c84(Unk63C7E4* self) {
    return self->unk_2478;
}
}
