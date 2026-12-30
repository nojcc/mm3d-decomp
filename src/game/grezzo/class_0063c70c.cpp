/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C70C. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c70c.h"

Unk63C70C::Unk63C70C() {
}

void Unk63C70C::vfunc_28(s32 arg) {
    UiWidget_SetMessage(this, textPane, arg, 0, 1, 0, 0);
}

void Unk63C70C::vfunc_20() {
}

// armcc keeps the string in the function's symbol, up to its terminating zero byte.
void Unk63C70C::vfunc_1C(void* arg) {
    Unk63C814::vfunc_1C(arg);
    textPane = UiLayout_FindWidget(this, "e_category_text_pane");
}

void Unk63C70C::vfunc_0C() {
    Unk63C814::vfunc_0C();
}

Unk63C70C::~Unk63C70C() {
    vfunc_0C();
}
