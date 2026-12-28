/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63C864 (include/grezzo/class_0063c864.h): slot 4, and slot 2 of its second vtable (0x63C8F8,
 * 0x6141D0), which calls slot 7. Slot 0 is not defined here, so this file does not emit the vtable. No assert string
 * names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063c864.h"

bool Unk63C864::vfunc_10(f32 x, f32 y, const Unk63CF28Rect* rect, u32 margin) {
    if (unk_024 == NULL) {
        return false;
    }

    f32 m = margin;
    f32 left = rect->left - m;
    f32 top = rect->top - m;
    f32 right = rect->right + m;
    f32 bottom = rect->bottom + m;

    return left <= x && x < right && top <= y && y < bottom;
}

void Unk63C864::Visitor_vfunc_08() {
    vfunc_1C();
}
