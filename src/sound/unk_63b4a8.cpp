/* RVCT 4.1 b1049 matched TU. */
/* The class at vtable 0x63B4A8 (include/sound/unk_63b4a8.h). No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "sound/unk_63b4a8.h"

Unk63B4A8::Unk63B4A8() : unk_260(0), unk_261(1) {
}

void* Unk63B4A8::Lookup_vfunc_10(u32 fileId) {
    return vfunc_10(fileId);
}

void* Unk63B4A8::vfunc_10(u32 fileId) {
    for (s32 i = 0; i < 9; i++) {
        if (pairs[i].fileId == fileId) {
            return pairs[i].file;
        }
    }
    return NULL;
}

void Unk63B4A8::vfunc_08() {
    for (s32 i = 0; i < 9; i++) {
        pairs[i].fileId = 0xFFFFFFFF;
        pairs[i].file = NULL;
    }
}

void* Unk63B4A8::vfunc_0C(u32 fileId, void* file) {
    s32 i;

    for (i = 0; i < 9; i++) {
        if (pairs[i].fileId == fileId) {
            void* old = pairs[i].file;

            pairs[i].file = file;
            return old;
        }
    }
    for (i = 0; i < 9; i++) {
        if (pairs[i].fileId == 0xFFFFFFFF) {
            pairs[i].fileId = fileId;
            pairs[i].file = file;
            return NULL;
        }
    }
    return NULL;
}
