/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63B314 (include/grezzo/class_0063b314.h): slots 0, 2 and 7. No assert string names the file, so
 * the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063b314.h"

void Unk63B314::FUN_005d4d18() {
    if (unk_51 && unk_50) {
        Unk63B314Handle* handle = this->handle;

        if (handle->ptr & ~1) {
            if (handle->ptr & 1) {
                FUN_001622ec();
            }
            FUN_001515dc((void*)(handle->ptr & ~1));
            handle->ptr = 0;
        }
        unk_50 = 0;
    }
}

void Unk63B314::FUN_005d4cb4(s32 offset, s32 whence) {
    s32 pos;

    switch (whence) {
        case 0:
            pos = start + offset;
            break;
        case 1:
            pos = stream.pos + offset;
            break;
        case 2:
            pos = start + size - offset;
            break;
        default:
            return;
    }
    if (pos < start) {
        pos = start;
    } else if (pos > start + size) {
        pos = start + size;
    }
    stream.FUN_005d0e64(pos, 0);
}

s32 Unk63B314::FUN_0060bb68() {
    return stream.pos - start;
}
