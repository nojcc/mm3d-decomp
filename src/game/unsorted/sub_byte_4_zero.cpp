/* armcc 5.04 b82 matched TU. */
/* FUN_0060d2b8 (0x60D2B8): whether the object at +0 exists and its byte at +4 is zero; 0 when there is none. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk60D2B8Sub {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u8 unk_4;
} Unk60D2B8Sub;

typedef struct Unk60D2B8 {
    /* 0x0 */ Unk60D2B8Sub* unk_0;
} Unk60D2B8;

extern "C" {

bool FUN_0060d2b8(Unk60D2B8* self) {
    if (self->unk_0 == NULL) {
        return false;
    }
    return self->unk_0->unk_4 == 0;
}
}
