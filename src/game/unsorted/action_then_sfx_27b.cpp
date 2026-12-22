/* armcc 5.04 b82 matched TU. */
/* FUN_00483460 (0x483460): runs the function at +0x210 and plays sound 0x100027B at the actor's position unless the
 * byte at +0x38 is 5. Written from the game's code. */
#include "global.h"

typedef struct Unk483460 {
    /* 0x000 */ char unk_000[0x24];
    /* 0x024 */ Vec3f pos;
    /* 0x030 */ char unk_030[0x8];
    /* 0x038 */ u8 unk_038;
    /* 0x039 */ char unk_039[0x1D7];
    /* 0x210 */ void (*func)(struct Unk483460* self, PlayState* play);
} Unk483460;

extern "C" {

void FUN_00483460(Unk483460* self, PlayState* play) {
    self->func(self, play);
    if (self->unk_038 != 5) {
        Audio_PlaySfx_AtPos(&self->pos, 0x100027B);
    }
}
}
