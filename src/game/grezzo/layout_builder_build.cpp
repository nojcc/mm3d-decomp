/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_0013bb0c (0x13BB0C), of LayoutBuilder.cpp, which the location record of its allocation names (line 302): walks a
 * layout's data twice, first to count what it needs and then to build it. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063aa4c.h"
#include "source_locations.h"

extern "C" {

#ifdef NON_MATCHING
// About 52 words off.
UiLayout* FUN_0013bb0c(Unk63AA60* self, u32 id, u32 flags, s32 arg3) {
    Unk63AA4C loader;

    self->unk_28 = arg3;
    self->unk_58 = flags;
    self->unk_1C = &loader;
    self->totalSize = 0;
    self->stopped = 0;
    if (self->unk_18 != NULL) {
        self->unk_18->vfunc_00(self, id, flags, arg3);
    }
    self->unk_20 = self->unk_08->vfunc_00(id);
    if (self->unk_20 != NULL) {
        const void* data = self->unk_20->data;
        u32 size = self->unk_20->size;

        self->counting = 1;
        if (loader.FUN_00150ac0(data, size, self) && !self->stopped) {
            self->counting = 0;
            self->buf = FUN_001df978(self->heap, self->totalSize, LOC_LayoutBuilder_cpp_302);
            if (self->buf != NULL) {
                self->base = (u8*)self->buf;
                self->capacity = self->totalSize;
                self->used = 0;
                loader.FUN_00150ac0(data, size, self);
                if (!self->stopped) {
                    if (self->unk_18 != NULL) {
                        self->unk_18->vfunc_04(self, id, flags, arg3, self->layout);
                    }
                    return (UiLayout*)self->layout;
                }
                if (self->unk_18 != NULL) {
                    self->unk_18->vfunc_04(self, id, flags, arg3, NULL);
                }
            }
        }
    }
    return NULL;
}
#endif
}
