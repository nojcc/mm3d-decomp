/* armcc 5.04 b82 matched TU. */
/* The resets of the two objects FUN_001cb900 clears (include/grezzo/unk_1d6628.h). Written from the game's code; no
 * assert string names the file. */
#include "global.h"
#include "grezzo/unk_1d6628.h"

extern "C" {

#ifdef NON_MATCHING
// 76 words off: armcc unrolls the loop over the unk_55 words (80 words); the game keeps it rolled (19 words), counting
// unk_55 down.
void FUN_001d6628(Unk1D6628* self) {
    s32 i;

    if (self->unk_56) {
        self->unk_56 = false;
        self->unk_04 = 0;
        self->unk_08 = 0;
        self->unk_0C = 0;
        self->unk_10 = 0;
        for (i = 0; i < self->unk_55; i++) {
            self->unk_1C[i] = 0;
        }
    }
}
#endif

void FUN_001d6780(Unk1D6780* self) {
    s32 i;

    if (self->unk_104) {
        self->unk_104 = false;
        for (i = 0; i < 2; i++) {
            self->unk_03C[i] = 0;
            self->unk_04C[i] = 0;
            self->unk_05C[i].unk_00 = 0;
            self->unk_05C[i].unk_04 = 0;
            self->unk_07C[i] = 0;
        }
    }
}
}
