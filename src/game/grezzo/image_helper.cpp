/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_0011f1b8 (0x11F1B8), of imageHelper.cpp, which the location records of its allocations name (lines 37, 38 and
 * 161): decodes a picture, making the memory for it when it has none. Written from the game's code, which
 * compares a halfword size with 0x10000 (0x11F254). */
#include "global.h"
#include "source_locations.h"
#include "unk_imagehelper.h"

#ifdef NON_MATCHING
static inline void SetNextPowerOfTwo(u16* dest, u32 value) {
    u32 pow = 1;

    while (pow < value) {
        pow <<= 1;
    }
    *dest = pow;
}

extern "C" {

// About 41 words off.
void FUN_0011f1b8(void* self, Unk11F1B8Image* img) {
    Unk12ECE8 decoder;
    u32 workSize = FUN_0012eff0();
    void* work = FUN_001df978(D_0072F7F0, workSize, LOC_imageHelper_cpp_161);

    if (work != NULL) {
        if (decoder.FUN_0012ece8(work, workSize)) {
            SetNextPowerOfTwo(&img->unk_20, img->unk_08);
            SetNextPowerOfTwo(&img->unk_22, img->unk_0A);
            if (decoder.unk_04 && img->unk_20 <= 0x10000) {
                decoder.unk_08 = img->unk_20;
            }

            if (img->unk_18 == NULL || img->unk_1C == NULL) {
                u64 size = (u64)2 * ((img->unk_20 + 7u) & ~7u) * ((img->unk_22 + 7u) & ~7u);

                img->unk_10 = size == (u32)size ? size : 0;
                if (img->unk_05) {
                    FUN_001dace8(D_0072F7F0, img->unk_18);
                    img->unk_18 = NULL;
                    FUN_001dace8(D_0072F7F0, img->unk_1C);
                    img->unk_1C = NULL;
                }
                img->unk_18 = FUN_001df978(D_0072F7F0, img->unk_10, LOC_imageHelper_cpp_37);
                img->unk_1C = FUN_001df978(D_0072F7F0, img->unk_10, LOC_imageHelper_cpp_38);
                img->unk_05 = 1;
            }
            decoder.FUN_0012ed3c(img->unk_18, img->unk_1C, img->unk_10, img->unk_14, img->unk_0C, img->unk_20,
                                 img->unk_22, 2);
            decoder.unk_04 = 0;
        }
        FUN_001dace8(D_0072F7F0, work);
    }
}
}
#endif
