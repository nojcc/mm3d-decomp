/* armcc 5.04 b82. FUN_0011f758 is NON_MATCHING: see the comment on it. */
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

#ifdef NON_MATCHING
// 2 words off. It matches with the last two fields set in a helper that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void FUN_0011f758(Unk11F758* self) {
    if (self->unk_2E0 == 1) {
        self->unk_2E2 = 2;
        self->unk_2E0 = 3;
        self->unk_2D8 = 0.0f;
        self->unk_2E1 = 2;
        self->unk_2E3 = 2;
        self->unk_2DC = 0.5f;
    }
}
#endif
}
