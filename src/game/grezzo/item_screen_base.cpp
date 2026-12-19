/* armcc 5.04 b82 matched TU. */
/* Functions of the Items screens' base (include/z3Dui.h): the Items screen's slot 34, which falls into the button
 * column's getter after it (the branch is armlink's --branchnop NOP; the getter is in item_screen_base_2.cpp), and the
 * base's slots 16 and 17, which open and close the title bar.
 * No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

UiLayout* FUN_005bfda0(ItemScreen* self, s32 column, s32 row) {
    if (column == 5) {
        return FUN_005bfdc4(self, row);
    }
    return self->cells[row * 5 + column];
}

void FUN_005c13cc(ItemScreen* self) {
    FUN_005a1410(self);
    FUN_00133adc(self->titleBar);
    UiAnimPlayer_Play(self->player, self->inAnim, 0, 0.0f);
}

void FUN_00133af4(ItemScreen* self) {
    FUN_005a15a8(self);
    FUN_00133b0c(self->titleBar);
}

ItemIcon* FUN_005c0f5c(ItemScreen* self, s32 column, s32 row) {
    return self->vtable->getCell(self, column, row)->icon;
}

s32 FUN_005c2250(ItemScreen* self, UiLayout* layout, s32* row) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->buttonIcons[i] == layout) {
            if (row != NULL) {
                *row = i;
            }
            return true;
        }
    }
    return false;
}
