/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_005e4f24 (0x5E4F24), of the class at vtable 0x63BBB4 (include/grezzo/class_0063bbb4.h): draws the model's opaque
 * meshes for mode 0 and the others for mode 1, building their commands the first time. Written from the game's code; no
 * zeldaret counterpart, and no assert string names the file. */
#include "global.h"
#include "grezzo/class_0063bbb4.h"
#include "grezzo/class_0063bc4c.h"

extern "C" {

#ifdef NON_MATCHING
// 14 words off: registers, and the test of the mode.
void FUN_005e4f24(void* arg, u32 mode) {
    Unk63BBB4* self = (Unk63BBB4*)arg;

    self->mode = mode;

    const Unk63BBB4MeshChunk* chunk = self->unk_04->model->meshSet->chunk;
    s32 count = mode == 0 ? chunk->opaqueCount : chunk->count - chunk->opaqueCount;

    if (self->res->unk_06 && self->res->unk_07) {
        if (mode == 0) {
            count = 0;
        } else if (mode == 1) {
            count = self->meshCount;
        }
    }
    if (count < 1) {
        return;
    }

    FUN_00132758(self->unk_14);
    if (!self->unk_04->unk_2E) {
        self->vfunc_5C();
        if (!self->res->unk_4F7) {
            Unk63BBB4MeshSet* meshSet = self->unk_04->model->meshSet;
            s32 offset = 0;

            for (s32 i = 0; i < self->meshCount; i++) {
                FUN_005e40a0(self, &meshSet->meshes[i], i, offset);
                offset += FUN_006103b0(&meshSet->meshes[i]).shape->count;
            }
        }
        self->unk_04->unk_2E = 1;
    }
    self->vfunc_50();
    FUN_005e34b4(self);
    FUN_001327f0(self->unk_14);
}
#endif
}
