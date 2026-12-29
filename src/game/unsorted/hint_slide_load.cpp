/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_001438f0 (0x1438F0): LayoutMenuHintPlayer.cpp's load of a hint's slides, at once or by a request it keeps.
 * Written from the game's code. */
#include <stdio.h>
#include "global.h"
#include "grezzo/class_00639d78.h"
#include "grezzo/class_0063c7e4.h"
#include "source_locations.h"

extern "C" {

#ifdef NON_MATCHING
// About 37 words off.
typedef struct Unk1438F0 {
    /* 0x00 */ char unk_00[0x48];
    /* 0x48 */ Unk63A094* request;
    /* 0x4C */ void* data;
    /* 0x50 */ u32 size;
} Unk1438F0;

void FUN_001438f0(Unk1438F0* self, s32 index, s32 async) {
    char path[0x100];
    Unk63C7E4* hint = (Unk63C7E4*)FUN_00169074();
    u32 id = FUN_0015ac08(hint, index);

    switch (FUN_0015ac90(hint, index)) {
        case 1:
            sprintf(path, "rom:/hint/slide/jh%03d.jslide", id);
            break;
        case 2:
            sprintf(path, "rom:/hint/slide/jf%03d.jslide", id);
            break;
    }

    Unk63A094* request = NULL;

    if (async) {
        if (FUN_0014f7c0(path)) {
            u32 size = FUN_00139694(path);

            request = FUN_0012b24c(path, FUN_001df978(D_0072F7F0, size, LOC_LayoutMenuHintPlayer_cpp_699), size);
            FUN_001f1990(&D_006F8180, request);
        }
    } else {
        self->data = NULL;
        self->size = 0;
        if (FUN_0014f7c0(path)) {
            u32 size = FUN_00139694(path);
            Unk63A094* file =
                FUN_0012b24c(path, FUN_001df978(D_0072F7F0, size, LOC_LayoutMenuHintPlayer_cpp_699), size);

            FUN_001f1990(&D_006F8180, file);
            if (file != NULL) {
                FUN_00160e94(file);
                self->data = file->GetData();
                self->size = file->GetSize();
                FUN_001de154(file);
            }
        }
    }
    self->request = request;
}
#endif
}
