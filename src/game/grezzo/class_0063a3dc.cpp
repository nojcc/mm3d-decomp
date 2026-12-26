/* armcc 5.04 b82 matched TU. */
/* What the Bombers' Notebook's buttons call. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The class's destructor is not defined here, so this file does not
 * emit the vtable. */
#include "grezzo/class_0063a3dc.h"

bool Unk63A3DC::OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4, UiScreenContext* context) {
    switch (unk_0D) {
        case 0:
            return FUN_005b0a70(this, button, x, y, arg3, arg4, context);
        case 1:
            return FUN_005b312c(this, button, x, y, arg3, arg4, context);
        case 2:
            return FUN_005b0650(this, button, x, y, arg3, arg4, context);
    }
    return false;
}
