/* armcc 5.04 b82 matched TU. */
/* FUN_00408758 (0x408758): draws the actor turned by its angle. Written from the game's code. */
#include "global.h"

typedef struct Unk408758 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x7C];
    /* 0x274 */ u8 flags;
    /* 0x275 */ char unk_275[0x35];
    /* 0x2AA */ s16 angle;
    /* 0x2AC */ char unk_2AC[0x4];
    /* 0x2B0 */ void* model;
} Unk408758;

extern "C" {

void FUN_00408758(Unk408758* self, PlayState* play) {
    FUN_00226120(&self->actor.modelMtx, 1, self->angle * (3.14159265f / 0x8000));
    FUN_001fe898(self->model, &self->actor.modelMtx);
    FUN_0020a898(self->model, 0);
    if (self->flags & 2) {
        FUN_002bfa58(self, play);
    }
}
}
