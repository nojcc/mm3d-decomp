/* RVCT 4.1 b1049 matched TU. */
/* Constructors that are both called for the elements of arrays and inlined into the ones around them, which RVCT does
 * only within a file. One of a channel's modulations (Unk5DAE28 in include/sound/track.h). FUN_005dadfc (0x5DADFC)
 * starts it; its constructor (0x5DAE28) is an array element's in the channel's, as are those of the record it starts
 * with (0x5D508C, from a track's) and of a block of samples (0x1C151C), which does nothing. Unk5D5F2C's (0x1B4F24) is
 * an array element's in the record of what a sequence's voice loads, and inlined into the wave voice's (Unk1B5CD8,
 * 0x1B5CD8), as the record's is. Unk1B5E04 (0x1B5E04) is the sequence's voice. Written from the game's code. */
#include "sound/track.h"
#include "sound/voice.h"

Unk1C151C::Unk1C151C() {
}

extern "C" {

void FUN_005dadfc(Unk5DAE28* self) {
    self->unk_14 = 0.0f;
    self->unk_18 = 1.0f;
    self->unk_10 = 0;
    self->unk_1C = 0;
    self->unk_1D = 0;
}
}

Unk1C2074::Unk1C2074() {
    FUN_001c2074(this);
}

Unk5DAE28::Unk5DAE28() : unk_10(0), unk_14(0.0f), unk_18(1.0f), unk_1C(0), unk_1D(0) {
}

Unk5D5F2C::Unk5D5F2C() : fileId(0xFFFFFFFF), data(NULL) {
}

Unk1B5CD8::Unk1B5CD8() : unk_A1(0), unk_A2(0), pool(NULL), task(NULL) {
}

#ifdef NON_MATCHING
// 4 words off: the game stores the second base's vtable before the third's, RVCT after it.
Unk1B5E04::Unk1B5E04() : unk_78(127), unk_165(0), unk_166(0), pool(NULL), task(NULL) {
    for (s32 i = 0; i < 16; i++) {
        tracks[i] = NULL;
    }
}
#endif
