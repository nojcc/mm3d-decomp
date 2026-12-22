/* armcc 5.04 b82 matched TU. */
/* FUN_003791e4 (0x3791E4): whether word N of the array at +0x12540 of its second argument is set. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk3791E4 {
    /* 0x0 */ char unk_0[0x12540];
    /* 0x12540 */ void* unk_12540[1];
} Unk3791E4;

extern "C" {

bool FUN_003791e4(void* arg0, Unk3791E4* self, s32 index) {
    return self->unk_12540[index] != NULL;
}
}
