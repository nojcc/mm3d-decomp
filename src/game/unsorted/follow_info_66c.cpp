/* armcc 5.04 b82 matched TU. */
/* FUN_005e6948 (0x5E6948): brings the state up to date with the info's. Written from the game's code. */
#include "global.h"
#include "grezzo/gpu_command_buffer.h"

struct Unk5E6948Info;
typedef struct Unk5E6948Info {
    /* 0x000 */ Color_RGBAf color; // the fog color FUN_005ece98 writes
    /* 0x010 */ char unk_010[0xC];
    /* 0x01C */ void* unk_01C;
    /* 0x020 */ char unk_020[0x4C];
    /* 0x06C */ char unk_06C[4];
    /* 0x070 */ char unk_070[0x5FC];
    /* 0x66C */ s32 unk_66C;
} Unk5E6948Info;

extern "C" {

void FUN_005e6948(Unk140E10* self, Unk5E6948Info* info) {
    FUN_005ece98(self, &info->color, info->unk_01C != NULL);
    if (self->unk_EC != info->unk_66C) {
        FUN_005ecf30((struct Unk5ECF30*)self, info->unk_06C);
        self->unk_EC = info->unk_66C;
    }
}
}
