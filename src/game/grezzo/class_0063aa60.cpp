/* armcc 5.04 b82 matched TU. */
/* The layout builder at vtable 0x63AA60 (include/grezzo/class_0063aa60.h). No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. No key function is defined here, so this
 * file does not emit the vtable. FUN_0012c88c (0x12C88C), written from the game's code, clears the builder's fields
 * (LayoutManager_Dtor calls it on its builder). */
#include "grezzo/class_0063aa60.h"
#include <new>

void Unk63AA60::vfunc_08(s32 index, void* data) {
    if (counting) {
        totalSize += sizeof(Unk63AC50);
        return;
    }
    Unk63AC50* obj = (Unk63AC50*)Alloc(sizeof(Unk63AC50));

    if (obj != NULL) {
        new (obj) Unk63AC50();
    }
    obj->Init(layout, data);
    layout->unk_144[index] = obj;
}

void Unk63AA60::vfunc_1C(s32 index, void* data) {
    if (counting) {
        totalSize += sizeof(Unk63AAC8);
        return;
    }
    Unk63AAC8* obj = (Unk63AAC8*)Alloc(sizeof(Unk63AAC8));

    if (obj == NULL) {
        FUN_005c46bc(1);
        return;
    }
    new (obj) Unk63AAC8();
    obj->Init(data);
    layout->unk_14C[index] = obj;
}

#ifdef NON_MATCHING
// About 2 words off. It matches with the two tests in nested ifs, which is steering (CONTRIBUTING section 6).
void Unk63AA60::vfunc_04(s32 arg) {
    if (!stopped && !arg) {
        FUN_005c46bc(2);
    }
}
#endif

void Unk63AA60::FUN_0012c88c() {
    heap = NULL;
    unk_08 = NULL;
    unk_0C = 0;
    unk_10 = 0;
    unk_14 = 0;
    unk_18 = NULL;
    unk_20 = NULL;
    layout = NULL;
    unk_28 = 0;
    base = NULL;
    capacity = 0;
    used = 0;
    buf = NULL;
    totalSize = 0;
    unk_44 = 0;
    unk_46 = 0;
    unk_48 = 0;
    counting = 0;
    stopped = 0;
    unk_4C = 0;
    unk_50 = 0;
    unk_54 = 0;
    unk_58 = 0;
}
