/* armcc 5.04 b82 matched TU. */
/* FUN_001b6714 (0x1B6714): passes each shown object's table value to it. Written from the game's code. */
#include "global.h"

struct Unk1B6714Obj {
    char unk_000[0x2C8];
    s32 unk_2C8;
};
struct Unk1B6714 {
    Unk1B6714Obj* objects[2];
    char unk_08[0x10];
    u8 active[2];
};

extern "C" {

void FUN_001b6714(Unk1B6714* self) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (self->active[i] && self->objects[i]->unk_2C8 != 0) {
            FUN_001b3074(self->objects[i], D_0061D3E4[i].unk_014);
        }
    }
}
}
