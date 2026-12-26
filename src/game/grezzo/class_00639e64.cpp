/* armcc 5.04 b82 matched TU. */
/* What the main screen's buttons call. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The class's destructor is not defined here, so this file does not
 * emit the vtable. */
#include "grezzo/class_00639e64.h"

inline bool Unk639E64::PressButton(UiStateLayout* button, f32 x, f32 y, UiScreenContext* context) {
    if (button->state == 3) {
        return false;
    }
    D_00656010 = button;
    if (!context->owner->unk_174) {
        if (GetHeldButton() != NULL) {
            GetHeldButton()->SetState(0);
            FUN_0059b2ec(this, button, 0);
        } else {
            button->SetState(2);
            FUN_0059b2ec(this, button, 1);
        }
    }
    return true;
}

bool Unk639E64::vfunc_00(UiStateLayout* button, f32 x, f32 y, UiScreenContext* context) {
    return PressButton(button, x, y, context);
}

bool Unk639E64::vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context) {
    UiStateLayout* held = GetHeldButton();

    if (arg3 && held == button && !context->owner->unk_174) {
        button->SetState(2);
        FUN_0059b2ec(this, button, 1);
        if (button != unk_68) {
            if (button == unk_4C) {
                D_00729000.unk_10EC |= 1;
            } else if (button == unk_48) {
                FUN_00609f28(&D_00729000, 0x400);
            } else if (button == unk_44) {
                FUN_00609f28(&D_00729000, 0x800);
            } else if (button == unk_50) {
                D_00729000.unk_10EC |= 2;
            }
        }
    }
    return false;
}

bool Unk639E64::OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4, UiScreenContext* context) {
    return FUN_0059a548(this, button, x, y, arg3, arg4, context);
}
