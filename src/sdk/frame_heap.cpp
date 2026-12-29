/* RVCT 4.1 b1049 matched TU. */
/* FUN_0014056c (0x14056C): drops the frames and frees the heap, if there is one. FUN_001561f0 (0x1561F0): makes a heap
 * in a buffer and adds its first frame. No assert string names the file, so the name is a placeholder. Written from the
 * game's code. */
#include "global.h"
#include "sdk/frame_list.h"

extern "C" {

void FUN_0014056c(Unk1669F0* self) {
    if (self->unk_0 != NULL) {
        FUN_00156158(self);
        FUN_00164f98(self->unk_0, 3);
        FUN_00154ff8(self->unk_0);
        self->unk_0 = NULL;
    }
}

#ifdef NON_MATCHING
// 2 words off: the order of adding the size and aligning the buffer (0x156234).
s32 FUN_001561f0(Unk1669F0* self, void* buffer, u32 size) {
    FUN_0014056c(self);

    u32 start = ((u32)buffer + 3) & ~3;
    u32 end = (u32)buffer + size;

    if (start > end) {
        return false;
    }
    self->unk_0 = FUN_00165168((void*)start, end - start, 0);
    if (self->unk_0 == NULL) {
        return false;
    }
    return FUN_00166a14(self) != 0;
}
#endif
}
