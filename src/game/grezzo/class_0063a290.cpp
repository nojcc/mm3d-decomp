/* armcc 5.04 b82 matched TU. */
/* What the gear screen's buttons call. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The class's destructor is not defined here, so this file does not
 * emit the vtable. */
#include "grezzo/class_0063a290.h"
#include "z3Dplay.h"

inline bool Unk63A290::HoldButton(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context) {
    PlayState* play = context->owner->gameState;

    if (play != NULL && play->unk_13D != 4) {
        play = NULL;
    }

    UiStateLayout* held = GetHeldButton();

    if (arg3 && held == button && play != NULL) {
        if (button == buttons[0] || button == buttons[1] || button == buttons[2]) {
            button->SetState(2);
        }
        return true;
    }
    return false;
}

inline bool Unk63A290::ReleaseButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4,
                                     UiScreenContext* context) {
    UiStateLayout* pressed = GetHeldButton();

    if (pressed != button) {
        return false;
    }
    if (!arg3) {
        D_00656010 = NULL;
        if (!arg4) {
            button->SetState(0);
            if (button == buttons[0] || button == buttons[1]) {
                FUN_00609f28(&D_00729000, 2);
            } else if (button == buttons[2]) {
                held = 1;
            }
        }
    } else {
        button->SetState(0);
    }
    return true;
}

bool Unk63A290::vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context) {
    return HoldButton(button, x, y, arg3, context);
}

bool Unk63A290::OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4, UiScreenContext* context) {
    return ReleaseButton(button, x, y, arg3, arg4, context);
}
