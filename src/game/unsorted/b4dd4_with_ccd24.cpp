/* armcc 5.04 b82 matched TU. */
/* FUN_001ccd88 (0x1CCD88): hands +0x84 to FUN_001b4dd4 with what FUN_001ccd24 returns for it, and returns its argument.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk1CCD88 {
    /* 0x0 */ char unk_0[0x84];
    /* 0x84 */ u32 unk_84;
} Unk1CCD88;

extern "C" {

void* FUN_001ccd24(Unk1CCD88* self); // 0x1CCD24
void FUN_001b4dd4(void* a, void* b); // 0x1B4DD4

Unk1CCD88* FUN_001ccd88(Unk1CCD88* self) {
    FUN_001b4dd4(FUN_001ccd24(self), &self->unk_84);
    return self;
}
}
