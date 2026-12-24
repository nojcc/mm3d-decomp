/* armcc 5.04 b82 matched TU. */
/* FUN_005e6948 (0x5E6948): brings the state up to date with the info's. Written from the game's code. */
#include "global.h"

typedef struct Unk5E6948 {
    /* 0x00 */ char unk_00[0xEC];
    /* 0xEC */ s32 unk_EC;
} Unk5E6948;

struct Unk5E6948Info;
typedef struct Unk5E6948Info {
    /* 0x000 */ char unk_000[0x1C];
    /* 0x01C */ void* unk_01C;
    /* 0x020 */ char unk_020[0x4C];
    /* 0x06C */ char unk_06C[4];
    /* 0x070 */ char unk_070[0x5FC];
    /* 0x66C */ s32 unk_66C;
} Unk5E6948Info;

extern "C" {

void FUN_005e6948(Unk5E6948* self, Unk5E6948Info* info) {
    FUN_005ece98(self, info, info->unk_01C != NULL);
    if (self->unk_EC != info->unk_66C) {
        FUN_005ecf30((struct Unk5ECF30*)self, info->unk_06C);
        self->unk_EC = info->unk_66C;
    }
}
}
