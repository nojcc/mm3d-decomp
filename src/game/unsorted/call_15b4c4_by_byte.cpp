/* armcc 5.04 b82 matched TU. */
/* FUN_00140cf0 (0x140CF0) and FUN_00140e5c (0x140E5C): call FUN_0015b4c4 with 2 when the byte at +0x14 (+0x18) is
 * 1, else with 1, and return their argument. Written from the game's code. */
#include "global.h"

typedef struct Unk140CF0 {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ u8 unk_14;
} Unk140CF0;

typedef struct Unk140E5C {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ u8 unk_18;
} Unk140E5C;

static inline void Unk140CF0_Release(Unk140CF0* self) {
    s32 type;

    if (self->unk_14 == 1) {
        type = 2;
    } else {
        type = 1;
    }
    FUN_0015b4c4(type, self);
}

static inline void Unk140E5C_Release(Unk140E5C* self) {
    s32 type;

    if (self->unk_18 == 1) {
        type = 2;
    } else {
        type = 1;
    }
    FUN_0015b4c4(type, self);
}

extern "C" {

Unk140CF0* FUN_00140cf0(Unk140CF0* self) {
    Unk140CF0_Release(self);
    return self;
}

Unk140E5C* FUN_00140e5c(Unk140E5C* self) {
    Unk140E5C_Release(self);
    return self;
}
}
