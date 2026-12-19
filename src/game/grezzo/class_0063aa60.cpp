/* armcc 5.04 b82 matched TU. */
/* The layout builder at vtable 0x63AA60 (include/grezzo/class_0063aa60.h). No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. No key function is defined here, so this
 * file does not emit the vtable. */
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

void Unk63AA60::vfunc_04(s32 arg) {
    if (!stopped) {
        if (!arg) {
            FUN_005c46bc(2);
        }
    }
}
