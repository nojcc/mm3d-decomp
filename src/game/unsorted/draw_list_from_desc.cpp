/* armcc 5.04 b82 matched TU. */
/* FUN_001f592c (0x1F592C): clears the model's description and sets it up again. FUN_0017db0c (0x17DB0C): a list of
 * draw commands made from this description. FUN_00194bd4 (0x194BD4): readies an empty list of draw commands from
 * this description. Written from the game's code. */
#include "global.h"
#include "unk_79cec0.h"

extern "C" {

static inline void SetDesc(Unk79CEC0* s) {
    s->unk_000 = &s->unk_004;
    if (s->unk_1F0 != NULL) {
        FUN_001c449c(s);
        s->unk_1F0 = NULL;
    }
}

Unk79CEC0* FUN_001f592c(Unk79CEC0* self, const Unk79CEC0Desc* desc) {
    self->unk_000 = NULL;
    self->unk_1F0 = NULL;
    self->unk_1F4 = 0;
    self->unk_1F8 = 0;
    self->unk_1FC = 0;
    self->unk_1E0[0] = 0;
    self->unk_1E0[1] = 0;
    self->unk_1E0[2] = 0;
    self->unk_1E0[3] = 0;
    self->unk_004 = *desc;
    SetDesc(self);
    FUN_001f1a94(self);
    return self;
}

Unk79CEC0* FUN_0017db0c(Unk79CEC0* self, const Unk79CEC0Desc* desc) {
    self->unk_000 = NULL;
    self->unk_1F0 = NULL;
    self->unk_1F4 = 0;
    self->unk_1F8 = 0;
    self->unk_1FC = 0;
    self->unk_1E0[0] = 0;
    self->unk_1E0[1] = 0;
    self->unk_1E0[2] = 0;
    self->unk_1E0[3] = 0;
    self->unk_004 = *desc;
    FUN_0017d9c4(self);
    SetDesc(self);
    FUN_001f1a94(self);
    return self;
}

Unk79CEC0* FUN_00194bd4(Unk79CEC0* self, const Unk79CEC0Desc* desc) {
    self->unk_000 = NULL;
    self->unk_1F0 = NULL;
    self->unk_1F4 = 0;
    self->unk_1F8 = 0;
    self->unk_1FC = 0;
    self->unk_1E0[0] = 0;
    self->unk_1E0[1] = 0;
    self->unk_1E0[2] = 0;
    self->unk_1E0[3] = 0;
    self->unk_004 = *desc;
    FUN_0017d9c4(self);
    SetDesc(self);
    FUN_001f1a94(self);
    return self;
}
}
