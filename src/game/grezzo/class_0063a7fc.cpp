/* armcc 5.04 b82 matched TU. */
/* The Items screens' base's slot 8 and what its buttons call (include/grezzo/class_0063a7fc.h). The destructor is not
 * defined here, so this file does not emit the vtable. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063a7fc.h"

void Unk63A7FC::Update(UiScreenContext* context) {
    Unk63A0DC::Update(context);
}

bool Unk63A7FC::vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context) {
    if (!arg3) {
        return false;
    }
    return FUN_005c1cc8(this, (s32)x, (s32)y, context);
}

bool Unk63A7FC::OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4, UiScreenContext* context) {
    return FUN_005bfdd0(this, button, x, y, arg3, arg4, context);
}
