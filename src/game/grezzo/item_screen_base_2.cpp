/* armcc 5.04 b82 matched TU. */
/* The Items screens' button column getter (include/z3Dui.h), apart from item_screen_base.cpp because the Items
 * screen's slot 34 there calls it out of line. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

UiLayout* FUN_005bfdc4(ItemScreen* self, s32 row) {
    return self->buttonIcons[row];
}
