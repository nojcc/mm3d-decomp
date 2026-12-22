/* armcc 5.04 b82 matched TU. */
/* FUN_00160a74 (0x160A74): clears the Vec3s at +0x36 of the member at +0x8628. Written from the game's code. */
#include "global.h"

typedef struct Unk160A74Sub {
    /* 0x00 */ char unk_00[0x36];
    /* 0x36 */ Vec3s unk_36;
} Unk160A74Sub;

typedef struct Unk160A74 {
    /* 0x0000 */ char unk_0000[0x8628];
    /* 0x8628 */ Unk160A74Sub unk_8628;
} Unk160A74;

extern "C" {

void FUN_00160a74(Unk160A74* self) {
    Unk160A74Sub* sub = &self->unk_8628;

    sub->unk_36.x = 0;
    sub->unk_36.y = 0;
    sub->unk_36.z = 0;
}
}
