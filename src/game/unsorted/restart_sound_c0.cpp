/* armcc 5.04 b82 matched TU. */
/* FUN_001c0280 (0x1C0280): stops the sound at +0xC0 and starts another in its place.
 * FUN_001c030c (0x1C030C): starts a sound there without stopping the one before. Written from the game's code. */
#include "global.h"
#include "sound/player.h"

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

u8 FUN_001c030c(Unk1C0280* self, s32 id, u32 flags, void* arg3) {
    s32 ok = FUN_00193ce4(self, &self->sound, id, arg3);
    PlayState* play = self->unk_EC;

    self->unk_DC = id;
    self->unk_E4 = 1;
    if (play != NULL) {
        self->unk_F8 = play->frames;
        if (play->unk_13D == 4 && play->unk_C4CA != 0) {
            FUN_00193dd4((Unk193F34*)self->sound, play->unk_C4CA >> 1);
        }
    }
    if (flags & 0x8000) {
        FUN_00193dd4((Unk193F34*)self->sound, 8);
    }
    return ok;
}
}
