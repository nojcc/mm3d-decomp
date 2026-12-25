/* armcc 5.04 b82 matched TU. */
/* Unk63CD68::FUN_00602ea8 (0x602EA8): closes the object at vtable 0x63CD68: gives its layout back, takes its listed
 * object off the list and frees it, and clears the fields its constructor clears. No assert string names the file, so
 * the name is a placeholder. No zeldaret counterpart. */
#include "grezzo/class_0063a708.h"

void Unk63CD68::FUN_00602ea8() {
    LayoutManager& layouts = LayoutManager::Get();

    D_00656010 = NULL;
    if (unk_08 != NULL) {
        layouts.Destroy(unk_08);
        unk_08 = NULL;
    }
    if (unk_18 != NULL) {
        Unk63C114::Get().Remove(unk_18);
        unk_18->vfunc_00();
        FUN_001dace8(D_0072F7F0, unk_18);
        unk_18 = NULL;
    }
    unk_0C = 0;
    unk_10 = 0.0f;
    unk_04 = 0;
    unk_14 = 0;
}
