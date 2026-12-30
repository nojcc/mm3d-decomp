/* armcc 5.04 b82 matched TU. */
/* FUN_0060abc0 (0x60ABC0): the Items or Masks screen's cell under a place that was touched, the item buttons' column
 * last: the cell whose size (slot 28) around its place (slot 19) holds it. The game halves the size before it asks for
 * the place (0x60AC28, 0x60AC2C). 0x5BFDD0 and 0x5C1CC8 call it. No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a7fc.h"

extern "C" {

bool FUN_0060abc0(ItemScreen* self, s32 x, s32 y, s32* column, s32* row) {
    s32 r;
    s32 c;
    f32 width;
    f32 height;

    for (r = 0; r < 4; r++) {
        for (c = 0; c <= self->buttonColumn; c++) {
            self->vfunc_70(c, r, &width, &height);

            f32 halfWidth = width * 0.5f;
            f32 halfHeight = height * 0.5f;
            Vec3f* pos = self->vfunc_4C(c, r);
            f32 dx = pos->x - x;
            f32 dy = pos->y - y;

            if (dx >= -halfWidth && dx <= halfWidth && dy >= -halfHeight && dy <= halfHeight) {
                *column = c;
                *row = r;
                return true;
            }
        }
    }
    return false;
}
}
