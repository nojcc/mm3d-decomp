/* armcc 5.04 b82 NON_MATCHING. */
/* LayoutDrawManager_DrawQueue (0x1267E8): draws a queue's layouts on a screen; the top one's go into the manager's own
 * command list first. Written from the game's code. */
#include "global.h"
#include "unk_6b35b0.h"

extern "C" {

#ifdef NON_MATCHING
// About 98 words off.
void LayoutDrawManager_DrawQueue(Unk6B35B0* self, s32 queue, s32 screen) {
    if (self->heap == NULL || self->queues[queue]->total <= 0) {
        return;
    }
    if (screen != 0) {
        if (!self->topOn) {
            return;
        }
    } else if (!self->touchOn) {
        return;
    }

    FUN_0012639c(FUN_0011630c(), screen, true);
    FUN_0013735c(self->list, self->before.unk_0, self->before.used, self->before.unk_8, self->before.unk_C, 0);
    FUN_001266cc(self, screen);
    FUN_00126578(self);
    FUN_0012308c(&self->camera, &FUN_0011630c()->viewMtx);
    {
        f32 projection[4][4];
        f32 other[4][4];
        f32 view[3][4];
        f32 inverse[3][4];

        FUN_001230dc(&self->camera, projection, view, other, inverse, true, self->unk_0A0, self->unk_09C);
    }
    FUN_00126314(FUN_0011630c(), self->unk_0A8 * (FUN_001272c4(&self->camera).ratio * 400.0f), self->camera.unk_50,
                 self->unk_0A4);
    D_006A3A88 = FUN_00135000(FUN_0011630c(), D_006A3A88);

    if (screen == 0) {
        LayoutDrawIterator it;
        LayoutDrawIterator end;

        for (FUN_0012734c(&it, self->queues[queue]);; FUN_00126b88(&it)) {
            FUN_00127338(&end, self->queues[queue]);
            if (!FUN_001273b4(&it, &end)) {
                break;
            }
            FUN_00126294(FUN_0011630c(), FUN_00127394(&it));
        }
        FUN_001262e0(FUN_0011630c());
    } else {
        if (screen == 1) {
            u32 previous;
            LayoutDrawIterator it;
            LayoutDrawIterator end;

            FUN_00136c28(0x207, &previous);
            nngxBindCmdlist(self->cmdlists[self->cmdlistIndex]);
            FUN_00129a44();
            for (FUN_0012734c(&it, self->queues[queue]);; FUN_00126b88(&it)) {
                FUN_00127338(&end, self->queues[queue]);
                if (!FUN_001273b4(&it, &end)) {
                    break;
                }
                FUN_00126294(FUN_0011630c(), FUN_00127394(&it));
            }
            FUN_001262e0(FUN_0011630c());
            FUN_0012961c();
            FUN_00129ad0(&self->drawn[queue].unk_0, &self->drawn[queue].used, &self->drawn[queue].unk_8,
                         &self->drawn[queue].unk_C);
            nngxBindCmdlist(previous);
        }
        FUN_0013735c(self->cmdlists[self->cmdlistIndex], self->drawn[queue].unk_0, self->drawn[queue].used,
                     self->drawn[queue].unk_8, self->drawn[queue].unk_C, 0);
    }

    FUN_0013735c(self->list, self->after.unk_0, self->after.used, self->after.unk_8, self->after.unk_C, 0);
    FUN_0012632c(FUN_0011630c(), 1);
}
#endif
}
