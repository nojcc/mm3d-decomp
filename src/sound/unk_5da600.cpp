/* RVCT 4.1 b1049 matched TU. */
/* FUN_005da600 (0x5DA600): adds to a voice's word at +0x168, capped at the word at +0x16C. Written from the game's
 * code. */
#include "sound/track.h"

void FUN_005da600(Unk63B520Node* self, s32 amount) {
    self->unk_168 += amount;
    self->unk_168 = CLAMP_MAX(self->unk_168, self->unk_16C);
}
