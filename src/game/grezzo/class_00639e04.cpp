/* armcc 5.04 b82 matched TU. */
/* What the buttons of the class at vtable 0x639E04 call. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The class's destructor is not defined here, so this file does not
 * emit the vtable. */
#include "grezzo/class_00639e04.h"
#include "z3Dplay.h"

bool Unk639E04::vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context) {
    PlayState* play = context->owner->gameState;

    if (play != NULL && play->unk_13D != 4) {
        play = NULL;
    }

    UiStateLayout* held = GetHeldButton();

    if (arg3 && held == button && play != NULL) {
        button->SetState(2);
        return true;
    }
    return false;
}
