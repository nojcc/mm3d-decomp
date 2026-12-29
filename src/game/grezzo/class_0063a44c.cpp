/* armcc 5.04 b82 matched TU. */
/* Unk63A44C's constructor (include/grezzo/class_0063a44c.h). No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is not defined here, so this file
 * does not emit the vtable.
 * FUN_001129ac (0x1129AC) updates the drawers and models of the eight queues: the drawers of the first six with one set
 * of two matrices and a vector, those of the last two with the other; Graph_DrawFrame calls it (0x106C04). FUN_00112af4
 * (0x112AF4) frees what FUN_001078ac makes; the destructor calls it. The call on each sampler is a NOP in the game
 * (0x112C44, 0x112C78), and what it called cannot be told: RemovedCall (symbols/removed.csv). Both are written from the
 * game's code. */
#include "grezzo/class_0063a44c.h"

Unk63A44C::Unk63A44C() {
    initialized = 0;
    unk_0008 = 0;
    unk_000C = 0;
    list = NULL;
}

extern "C" {

void FUN_001129ac(Unk63A44C* self, MtxF* arg1, MtxF* arg2, Vec3f* arg3, MtxF* arg4, MtxF* arg5, Vec3f* arg6) {
    u32 i;
    u32 j;

    for (i = 0; i < LAYOUT_DRAW_QUEUE_TOUCH; i++) {
        for (j = 0; j < self->queueCounts[i]; j++) {
            self->queues[i][j]->vfunc_2C(arg4, arg5, arg6);
        }
        for (j = 0; j < self->unk_6578[i]; j++) {
            Model_Update(self->unk_6598[i][j]);
        }
    }
    for (i = LAYOUT_DRAW_QUEUE_TOUCH; i < LAYOUT_DRAW_QUEUE_COUNT; i++) {
        for (j = 0; j < self->queueCounts[i]; j++) {
            self->queues[i][j]->vfunc_2C(arg1, arg2, arg3);
        }
        for (j = 0; j < self->unk_6578[i]; j++) {
            Model_Update(self->unk_6598[i][j]);
        }
    }
}

void FUN_00112af4(Unk63A44C* self) {
    u32 i;

    if (!self->initialized) {
        return;
    }

    for (i = 0; i < BOARD_COUNT; i++) {
        if (self->drawers[i] != NULL) {
            FUN_001b6574(FUN_001df8b8(), self->drawers[i]);
            self->drawers[i] = NULL;
        }
    }
    for (i = 0; i < BOARD_COUNT; i++) {
        if (self->drawers2[i] != NULL) {
            FUN_001b6574(FUN_001df8b8(), self->drawers2[i]);
            self->drawers2[i] = NULL;
        }
    }
    for (i = 0; i < BOARD_COUNT; i++) {
        if (self->drawers3[i] != NULL) {
            FUN_001b6574(FUN_001df8b8(), self->drawers3[i]);
            self->drawers3[i] = NULL;
        }
    }
    if (self->list != NULL) {
        self->list->~Unk79CEC0();
        FUN_001dace8(D_0072F7F0, self->list);
        self->list = NULL;
    }
    for (i = 0; i < BOARD_COUNT; i++) {
        if (self->lists[i] != NULL) {
            self->lists[i]->~Unk79CEC0();
            FUN_001dace8(D_0072F7F0, self->lists[i]);
            self->lists[i] = NULL;
        }
    }
    for (i = 0; i < BOARD_COUNT; i++) {
        if (self->lists2[i] != NULL) {
            self->lists2[i]->~Unk79CEC0();
            FUN_001dace8(D_0072F7F0, self->lists2[i]);
            self->lists2[i] = NULL;
        }
    }
    for (i = 0; i < BOARD_COUNT; i++) {
        if (self->samplers[i] != NULL) {
            RemovedCall(self->samplers[i]);
            FUN_001dace8(D_0072F7F0, self->samplers[i]);
            self->samplers[i] = NULL;
        }
    }
    for (i = 0; i < BOARD_COUNT; i++) {
        if (self->samplers2[i] != NULL) {
            RemovedCall(self->samplers2[i]);
            FUN_001dace8(D_0072F7F0, self->samplers2[i]);
            self->samplers2[i] = NULL;
        }
    }
    self->initialized = 0;
}
}
