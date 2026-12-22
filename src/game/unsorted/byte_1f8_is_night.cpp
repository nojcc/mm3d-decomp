/* armcc 5.04 b82 matched TU. */
/* FUN_0040bc28 (0x40BC28): stores the low byte of gCommonData.save.isNight at +0x1F8. Written from the game's code. */
#include "global.h"

typedef struct Unk40BC28 {
    /* 0x000 */ char unk_000[0x1F8];
    /* 0x1F8 */ u8 unk_1F8;
} Unk40BC28;

extern "C" {

void FUN_0040bc28(Unk40BC28* self) {
    self->unk_1F8 = gCommonData.save.isNight;
}
}
