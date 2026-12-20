/* armcc 5.04 b82 matched TU. */
/* UiScreenContext_Get (0x1B01B4): the touch screen's context, gUiScreenContext (include/z3Dui.h). Written from the
 * game's code: no zeldaret counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

UiScreenContext* UiScreenContext_Get(void) {
    return &gUiScreenContext;
}
}
