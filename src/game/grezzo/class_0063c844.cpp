/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63C844 (include/grezzo/class_0063c844.h): slot 4. Slot 0 is not defined here, so this file
 * does not emit the vtable. No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No
 * zeldaret counterpart. */
#include "grezzo/class_0063c844.h"

bool Unk63C844::vfunc_10(f32 x, f32 y, const Unk63C844Circle* circle, bool grow) {
    f32 radius = circle->radius;
    f32 dx;
    f32 dy;

    if (grow) {
        radius += 1.0f;
    }
    dx = x - circle->x;
    dy = y - circle->y;
    return SQ(dx) + SQ(dy) <= SQ(radius);
}
