/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_00144454 (0x144454): MoviePlayer.cpp's setup, done once: makes the two pairs of frame textures and their
 * samplers, the player's heap and locks, sets three pairs of allocation functions and the color conversion and starts
 * the player's thread. Written from the game's code. */
#include "grezzo/movie_player.h"
#include <new>
#include <string.h>
#include "global.h"
#include "unk_79cec0.h"
#include "unk_6a40bc.h"
#include "sdk/error.h"
#include "source_locations.h"

extern "C" {

#ifdef NON_MATCHING
// About 91 words off.
s32 FUN_00144454(void* m, u32 heapStart, u32 heapSize, u32 arg3) {
    MoviePlayer* self = (MoviePlayer*)m;

    if (self->unk_009 == 0) {
        const Unk1F1EBCDesc samplerDesc = { { 0x2600, 0x2600, 0x812F, 0x812F }, 0, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } };
        Unk17D8CCDesc desc = { 0 };
        s32 i;
        s32 j;

        desc.size = 0x60000;
        desc.unk_04 = 1;
        desc.width = 512;
        desc.height = 256;
        desc.format = 0x6754;
        desc.type = 0x1401;

        self->unk_009 = 1;
        self->unk_00A = 1;
        self->unk_00B = arg3;

        void* work = FUN_001df978(D_0072F7F0, 0x60000, LOC_MoviePlayer_cpp_129);

        if (work == NULL) {
            FUN_001594a4(self);
            return 0;
        }
        memset(work, 0, 0x60000);
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                FUN_0017d8cc(&self->textures[i][j], &desc, work, 0);
                FUN_001f1ebc(&self->samplers[i][j], self->textures[i][j].GetUnk4C(), &samplerDesc);
            }
        }
        FUN_001dace8(D_0072F7F0, work);

        self->heapStart = (void*)heapStart;
        self->heapSize = heapSize;
        FUN_0013cb38(&self->heap, self->heapStart, heapSize, 0);
        FUN_0013c6ac(&self->heap.lock);

        self->stack = (u8*)FUN_001df978(D_0072F7F0, 0x1000, LOC_MoviePlayer_cpp_169);
        if (self->stack == NULL) {
            FUN_001594a4(self);
            return 0;
        }

        FUN_0015b908(FUN_00158b28, FUN_0015942c);
        FUN_0015ba3c(FUN_00158b28, FUN_0015942c);
        FUN_0015ba8c(FUN_0015965c, FUN_0015942c);
        FUN_001512fc();
        FUN_0013c6ac(&self->lock);
        self->unk_008 = 2;
        self->unk_00A = 0;

        MoviePlayer* param = self;
        Unk162168Type type;

        type.size = sizeof(param);
        type.copy = FUN_0015cbf8;
        type.destroy = FUN_0015cc24;
        type.run = FUN_0015cc14;

        Sdk_FatalIfFailed(FUN_00162168(self->thread, &type, FUN_00158d70, &param, self->stack + 0x1000, 20, -2, 0));
    }
    return 1;
}
#endif
}
