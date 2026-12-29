/* armcc 5.04 b82. */
/* FUN_00160afc (0x160AFC) is NON_MATCHING: 2 words off, the order of clearing r5 and copying the size (0x160B04).
 * Written from the game's code. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
void FUN_00160afc(void* data, u32 size, Unk198690* self) {
    self->unk_01F0 = data;
    FUN_001d4614(&self->zarInfo, -1, data, size, 0);
    FUN_0017ef04(&self->unk_0290, &self->zarInfo);
    FUN_001971d8(&self->unk_0290, 0, 0, 0, 1.0f);
    FUN_0017f804(self, &self->zarInfo);
    FUN_00198690(self, 0, 0, 1.0f);
    self->unk_440E = true;
    self->unk_440C = 0;
}
#endif
}
