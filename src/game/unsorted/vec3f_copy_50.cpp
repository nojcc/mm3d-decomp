/* armcc 5.04 b82 matched TU. */
/* FUN_00500c8c (0x500C8C): copies a Vec3f into +0x50. Written from the game's code. */
#include "global.h"

typedef struct Unk500C8C {
    /* 0x00 */ char unk_00[0x50];
    /* 0x50 */ Vec3f unk_50;
} Unk500C8C;

extern "C" {

void FUN_00500c8c(Unk500C8C* self, Vec3f* src) {
    self->unk_50 = *src;
}
}
