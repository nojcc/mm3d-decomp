/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63CEB8 (include/grezzo/class_0063ceb8.h): slot 4. Slot 0 is not defined here, so this file
 * does not emit the vtable. No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No
 * zeldaret counterpart. */
#include "grezzo/class_0063ceb8.h"

bool Unk63CEB8::vfunc_10(f32 x, f32 y, const Unk63CF28Rect* rect, u32 margin) {
    if (!unk_0C) {
        return false;
    }

    f32 m = margin;
    f32 left = rect->left - m;
    f32 top = rect->top - m;
    f32 right = rect->right + m;
    f32 bottom = rect->bottom + m;

    return left <= x && x < right && top <= y && y < bottom;
}
