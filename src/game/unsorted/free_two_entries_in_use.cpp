/* armcc 5.04 b82 matched TU. */
/* FUN_001681d0 (0x1681D0): frees both of the object's entries that are in use: a texture, a model and a draw list.
 * The two calls on each model are NOPs in the game (symbols/removed.csv). Written from the game's code. */
#include "global.h"

struct Unk1681D0 {
    /* 0x00 */ void* unk_00[2];
    /* 0x08 */ void* lists[2]; // Unk79CEC0
    /* 0x10 */ void* models[2];
    /* 0x18 */ u8 inUse[2];
};

extern "C" {

void FUN_001681d0(Unk1681D0* self) {
    u32 manager = FUN_001df8b8();

    for (s32 i = 0; i < 2; i++) {
        if (self->inUse[i]) {
            if (self->unk_00[i] != NULL) {
                FUN_001b6574(manager, self->unk_00[i]);
                self->unk_00[i] = NULL;
            }
            if (self->models[i] != NULL) {
                RemovedCall(self->models[i]);
                RemovedCall(self->models[i]);
                FUN_001dace8(D_0072F7F0, self->models[i]);
                self->models[i] = NULL;
            }
            if (self->lists[i] != NULL) {
                FUN_001c449c(self->lists[i]);
                FUN_001c4514(self->lists[i]);
                FUN_001dace8(D_0072F7F0, self->lists[i]);
                self->lists[i] = NULL;
            }
            self->inUse[i] = false;
        }
    }
}
}
