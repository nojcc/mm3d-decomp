/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C2B8. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is not defined here, so this
 * file does not emit the vtable. */
#include "grezzo/class_0063c2b8.h"

void Unk63C2B8::vfunc_28(s32 index, s32 arg) {
    UiWidget_SetMessage(this, slots[index], arg, 9, 1, 0, 0);
}
