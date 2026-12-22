/* armcc 5.04 b82 matched TU. */
/* FUN_001cdb18 (0x1CDB18): a parameter's value as a float, by the type of the parameter: a float, a bool or an integer.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk1CDB18Info {
    /* 0x0 */ char unk_0[0x2];
    /* 0x2 */ u8 type;
} Unk1CDB18Info;

typedef struct Unk1CDB18 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk1CDB18Info* info;
} Unk1CDB18;

typedef struct Unk1CDB18Param {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ union {
        f32 f;
        s32 i;
        u8 b;
    } value;
} Unk1CDB18Param;

extern "C" {

f32 FUN_001cdb18(Unk1CDB18* self, Unk1CDB18Param* param) {
    switch (self->info->type) {
        case 9:
            return param->value.b ? 1.0f : 0.0f;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            return param->value.f;
        case 19:
            return param->value.i;
        default:
            return 0.0f;
    }
}
}
