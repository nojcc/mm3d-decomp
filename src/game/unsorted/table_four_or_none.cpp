/* armcc 5.04 b82. FUN_001bd62c is NON_MATCHING: see the comment on it. */
/* FUN_001bd62c (0x1BD62C): copies the first four values of its table, -1 for the ones it does not have. Written from
 * the game's code. */
#include "sdk/sound_archive.h"

extern "C" {

#ifdef NON_MATCHING
// 3 words off. It matches with the table read through a getter that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void FUN_001bd62c(Unk1BD78C* self, s32* out) {
    Unk1BD62CTable* table = (Unk1BD62CTable*)((u8*)self + self->tableOffset);

    if (table->count <= 0) {
        out[0] = -1;
    } else {
        out[0] = table->values[0];
    }
    if (table->count <= 1) {
        out[1] = -1;
    } else {
        out[1] = table->values[1];
    }
    if (table->count <= 2) {
        out[2] = -1;
    } else {
        out[2] = table->values[2];
    }
    if (table->count <= 3) {
        out[3] = -1;
    } else {
        out[3] = table->values[3];
    }
}
#endif
}
