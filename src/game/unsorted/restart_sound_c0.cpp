/* armcc 5.04 b82 matched TU. */
/* FUN_001c0280 (0x1C0280): stops the sound at +0xC0 and starts another in its place. Written from the game's code. */
#include "global.h"

extern "C" {

u8 FUN_001c0280(Unk1C0280* self, s32 id, s32 arg) {
    if (self->sound != NULL) {
        FUN_00193e1c(self->sound, 0);
    }
    s32 ok = FUN_0017bf64(self, &self->sound, id, arg);
    self->unk_DC = id;
    self->unk_E4 = 0;
    if (self->unk_EC != NULL) {
        self->unk_F8 = self->unk_EC->frames;
    }
    FUN_001b311c(self);
    return ok;
}
}
