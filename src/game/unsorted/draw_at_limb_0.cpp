/* armcc 5.04 b82 matched TU. */
/* FUN_00247c24 (0x247C24): draws limb 0's model at the actor's matrix. Written from the game's code. */
#include "global.h"

typedef struct Unk247C24 {
    /* 0x000 */ char unk_000[0x538];
    /* 0x538 */ char unk_538[12];
    /* 0x544 */ char unk_544[16];
    /* 0x554 */ char unk_554[18];
    /* 0x566 */ u16 unk_566;
} Unk247C24;

extern "C" {

void FUN_00247c24(void* skel, s32 limb, void* arg, Unk247C24* self) {
    if (limb == 0) {
        FUN_004e9c44(self, self->unk_538, arg, self->unk_544, self->unk_554, self->unk_566, 1.0f, 1.0f, 1.0f);
    }
}
}
