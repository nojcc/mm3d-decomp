/* armcc 5.04 b82. */
/* FUN_00160afc (0x160AFC) is NON_MATCHING: 2 words off, the order of clearing r5 and copying the size (0x160B04).
 * FUN_0014de64 (0x14DE64),
 * NON_MATCHING, builds the parts and asks for the file. Written from the game's code. */
#include <new>

#include "global.h"

extern "C" {

#ifdef NON_MATCHING
void FUN_00160afc(void* data, u32 size, void* arg) {
    Unk198690* self = (Unk198690*)arg;

    self->unk_01F0 = data;
    FUN_001d4614(&self->zarInfo, -1, data, size, 0);
    FUN_0017ef04(&self->unk_0290, &self->zarInfo);
    FUN_001971d8(&self->unk_0290, 0, 0, 0, 1.0f);
    FUN_0017f804(self, &self->zarInfo);
    FUN_00198690(self, 0, 0, 1.0f);
    self->unk_440E = true;
    self->unk_440C = 0;
}

// 4 words off: the order of the first three moves (0x14DE68), and the sky's address is added to from r4 (0x14DE78).
void FUN_0014de64(Unk157D20* loader, Unk198690* sky, bool upsideDown) {
    sky->unk_01F0 = NULL;
    sky->unk_440E = false;
    sky->unk_440F = upsideDown;
    new (&sky->unk_0000) Unk169AEC;
    new (&sky->unk_0290) Unk1971D8;
    new (&sky->zarInfo) Unk179888;
    FUN_00167bf0(loader, "rom:/kankyo/sky.gar.lzs", 0x50000000, FUN_00160afc, sky);
}
#endif
}
