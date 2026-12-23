/* armcc 5.04 b82 matched TU. */
/* FUN_002ad104 (0x2AD104): moves the float at +0x2060 towards 0. Written from the game's code. */
#include "global.h"

typedef struct Unk2AD104 {
    /* 0x0000 */ char unk_0000[0x2060];
    /* 0x2060 */ f32 unk_2060;
} Unk2AD104;

extern "C" {

void FUN_002ad104(Unk2AD104* self) {
    Math_SmoothStepToF(&self->unk_2060, 0.0f, 0.02f, 0.8f, 0.4f);
}
}
