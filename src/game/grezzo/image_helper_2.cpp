/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_001112f8 (0x1112F8), of imageHelper.cpp, which the location record of its allocation names (line 60): serves a
 * queue of pictures, decoding one or encoding it at the best quality that works. FUN_0011f1b8, which it calls, is in
 * image_helper.cpp. Written from the game's code, which
 * compares a halfword size with 0x10000 (0x111400). */
#include "global.h"
#include "source_locations.h"
#include "unk_imagehelper.h"
#include <stdlib.h>

extern "C" {

#ifdef NON_MATCHING
// About 50 words off.
void FUN_001112f8(Unk1112F8* self) {
    if (self == NULL) {
        abort();
    }
    while (self->unk_4058) {
        Unk11F1B8Image* img = (Unk11F1B8Image*)FUN_0015ccb4(self);

        if (img == NULL) {
            continue;
        }
        switch (img->unk_04) {
            case 0:
                FUN_0011f1b8(self, img);
                break;

            case 1: {
                Unk122C00 encoder;
                u32 workSize = FUN_00122ecc(2);
                void* work = FUN_002ff594(workSize);

                if (work != NULL) {
                    if (encoder.FUN_00122c00(work, workSize, 2)) {
                        if (img->unk_05) {
                            FUN_001dace8(D_0072F7F0, img->unk_1C);
                            img->unk_1C = NULL;
                        }
                        img->unk_1C = FUN_001df978(D_0072F7F0, img->unk_10, LOC_imageHelper_cpp_60);
                        img->unk_05 = 1;
                        if (encoder.unk_04 && img->unk_08 <= 0x10000) {
                            encoder.unk_18 = img->unk_08;
                        }

                        for (u32 quality = 100; quality != 0; quality -= 10) {
                            u32 size = encoder.FUN_00122d0c(img->unk_1C, img->unk_10, img->unk_14, img->unk_18,
                                                            img->unk_08, img->unk_0A, quality, 2, 7, 0, 0);

                            if (encoder.FUN_001272a8() == 0) {
                                img->unk_10 = size;
                                break;
                            }
                        }
                        encoder.unk_04 = 0;
                    }
                    FUN_00300238(work);
                }
                break;
            }
        }
        img->unk_06 = 1;
    }
}
#endif
}
