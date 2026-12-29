/* armcc 5.04 b82 NON_MATCHING. */
/* LayoutFactory_Init (0x145200): keeps the class of each of the project's layouts, found by its name. The location at
 * 0x145254 names LayoutFactory.cpp. Written from the game's code. */
#include "global.h"
#include "source_locations.h"
#include "z3Dlayout.h"
#include <string.h>

extern "C" {

#ifdef NON_MATCHING
// 60 words off: the registers of the loops.
s32 LayoutFactory_Init(LayoutFactory* self, LayoutProject* project, void* heap) {
    s32 i;
    s32 j;

    if (self->unk_C != NULL) {
        FUN_001dace8(self->unk_14, self->unk_C);
    }
    self->unk_C = NULL;
    self->unk_10 = 0;
    self->unk_8 = LAYOUT_CLASS_COUNT;
    self->unk_4 = D_0061DD40;
    self->unk_14 = heap;

    self->unk_10 = project->numNames;
    self->unk_C = (s32*)FUN_001df978(heap, self->unk_10 * sizeof(s32), LOC_LayoutFactory_cpp_189);

    for (i = 0; i < self->unk_10; i++) {
        const char* name = project->names[i].name;

        self->unk_C[i] = -1;
        for (j = 0; j < LAYOUT_CLASS_COUNT; j++) {
            if (self->unk_4[j].flags != 0) {
                if ((self->unk_4[j].flags & 1) && strstr(name, self->unk_4[j].name) != NULL) {
                    self->unk_C[i] = j;
                    break;
                }
            } else if (strcmp(self->unk_4[j].name, name) == 0) {
                self->unk_C[i] = j;
                break;
            }
        }
    }
    return true;
}
#endif
}
