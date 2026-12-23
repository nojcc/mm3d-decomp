/* armcc 5.04 b82 matched TU. */
/* FUN_0011f758 (0x11F758): moves the state 1 on to 3. Written from the game's code. */
#include "global.h"

typedef struct Unk11F758 {
    /* 0x000 */ char unk_0[0x2D8];
    /* 0x2D8 */ f32 unk_2D8;
    /* 0x2DC */ f32 unk_2DC;
    /* 0x2E0 */ u8 unk_2E0;
    /* 0x2E1 */ u8 unk_2E1;
    /* 0x2E2 */ u8 unk_2E2;
    /* 0x2E3 */ u8 unk_2E3;
} Unk11F758;

extern "C" {

static inline void Fade_Set(Unk11F758* self, f32 length) {
    self->unk_2E3 = 2;
    self->unk_2DC = length;
}

void FUN_0011f758(Unk11F758* self) {
    if (self->unk_2E0 == 1) {
        self->unk_2E2 = 2;
        self->unk_2E0 = 3;
        self->unk_2D8 = 0.0f;
        self->unk_2E1 = 2;
        Fade_Set(self, 0.5f);
    }
}
}
