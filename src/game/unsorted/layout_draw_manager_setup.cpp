/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_00106128 (0x106128): LayoutDrawManager.cpp's setup of the object LayoutDrawManager_Get returns: frees an earlier
 * setup, makes the six draw lists, records the commands drawn before and after a queue and makes the two command lists.
 * Written from the game's code. */
#include <new>
#include "z3Dlayout.h"
#include "unk_6b35b0.h"
#include "global.h"
#include "z3Dgfx.h"
#include "grezzo/class_0063bc80.h"
#include "source_locations.h"

extern "C" {

#ifdef NON_MATCHING
// About 44 words off.
void FUN_00106128(Unk6B35B0* self, void* data, void* heap) {
    u32 previous;
    s32 i;

    if (self->heap != NULL) {
        FUN_0011aee8(2, self->cmdlists);
        FUN_0011aee8(1, &self->list);
        self->list = 0;
        self->cmdlists[0] = 0;
        self->cmdlists[1] = 0;
        for (i = 0; i < 6; i++) {
            self->queues[i]->~LayoutDrawList();
            FUN_001dace8(self->heap, self->queues[i]);
            self->queues[i] = NULL;
        }
        self->heap = NULL;
    }

    self->heap = heap;
    for (i = 0; i < 6; i++) {
        self->queues[i] =
            new (FUN_001df978(self->heap, sizeof(LayoutDrawList), LOC_LayoutDrawManager_cpp_82)) LayoutDrawList();
    }

    Unk114280 builder;
    void* buf = FUN_001df978(self->heap, FUN_00116ea8(&builder, data), LOC_LayoutDrawManager_cpp_92);

    FUN_00107f08(&builder, data, 0, -1, buf);
    FUN_00136c28(0x207, &previous);

    s32 size = FUN_0011630c()->unk_20 + FUN_0011630c()->unk_34 + 0x1000;

    FUN_0011b050(1, &self->list);
    nngxBindCmdlist(self->list);
    FUN_0011ae00(size, 2);

    FUN_00129a44();
    u8* start = (u8*)gPicaCommandNext;
    u8* end = FUN_001099d8(FUN_0011630c(), start);
    gPicaCommandNext = (u32*)FUN_00109a40(end, end - start + 8);
    FUN_0012961c();
    FUN_00129ad0(&self->before.unk_0, &self->before.used, &self->before.unk_8, &self->before.unk_C);

    FUN_00129a44();
    start = (u8*)gPicaCommandNext;
    end = FUN_0010a244(&builder, FUN_001099ac(FUN_0011630c(), start));
    gPicaCommandNext = (u32*)FUN_00109a40(end, end - start + 8);
    FUN_0012961c();
    FUN_00129ad0(&self->after.unk_0, &self->after.used, &self->after.unk_8, &self->after.unk_C);

    FUN_0011b050(2, self->cmdlists);
    nngxBindCmdlist(self->cmdlists[0]);
    FUN_0011ae00(0x20000, 6);
    nngxBindCmdlist(self->cmdlists[1]);
    FUN_0011ae00(0x20000, 6);
    nngxBindCmdlist(previous);

    FUN_00114e44(&self->camera);
    FUN_001dace8(self->heap, buf);
    self->topOn = 1;
    self->touchOn = 1;
}
#endif
}
