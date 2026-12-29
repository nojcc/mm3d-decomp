/* RVCT 4.1 b1049 matched TU. */
/* FUN_001c2404 (0x1C2404): works out the mix of each of an output's voices and hands it to the voice. The mix is
 * cleared when built (0x1C2414) and again by the function (0x1C2444). Written from the game's code. */
#include "sound/unk_1c2404.h"

extern "C" {

void FUN_001c2404(Unk5D60F8* self) {
    Unk1C2404Mix mix;

    memset(&mix, 0, sizeof(mix));

    for (s32 i = 0; i < self->count; i++) {
        void* voice = self->voices[i];
        if (voice != NULL) {
            FUN_001cc1f4(self, i, &mix);
            FUN_001d0950(voice, &mix);
        }
    }
}
}
