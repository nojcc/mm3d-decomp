/* armcc 5.04 b82 matched TU. */
/* Readers of the float entries of the object in include/grezzo/unk_23d590.h. No assert string names the file.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "global.h"
#include "grezzo/unk_23d590.h"

#ifdef NON_MATCHING
// The game computes the first copy's offset (0xE8 + index * 0x18) and loads it before the second offset; b82 builds
// both offsets first and holds them in other registers. The same in FUN_0023d5f8. Written with plain integer fields
// both match, but the caller at 0x239334 reads the copies as floats.
void Unk23D590::FUN_0023d590(s32 record, s32 index, f32* out) {
    CopyF32(&out[0], &records[record].entries[index].unk_00);
    CopyF32(&out[1], &records[record].entries[index].unk_04);
}
#endif

void Unk23D590::FUN_0023d5d4(s32 record, s32 index, f32* out) {
    CopyF32(out, &records[record].entries[index].unk_10);
}

#ifdef NON_MATCHING
void Unk23D590::FUN_0023d5f8(s32 record, s32 index, f32* out) {
    CopyF32(&out[0], &records[record].entries[index].unk_08);
    CopyF32(&out[1], &records[record].entries[index].unk_0C);
}
#endif
