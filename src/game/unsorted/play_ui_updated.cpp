/* armcc 5.04 b82 matched TU. */
/* Play_UiUpdated (0x161964), which the screens run after their own layouts (docs/ui.md): the message window's step
 * and the Telop layout's UiLayout_Calc with the owner's step. Its tail call of UiLayout_Calc, the next function, is a
 * NOP (armlink's --branchnop). In its own unit so armcc keeps UiLayout_Calc out of line. Written from the game's code:
 * no zeldaret counterpart, and the name is a placeholder. */
#include "grezzo/class_0063a0dc.h"

extern "C" {

void Play_UiUpdated(PlayState* play) {
    MessageMgr* mgr = MessageMgr_Get();
    MessageWindow* window = mgr->window;
    UiLayout* layout = mgr->layout;
    f32 step = FUN_0013908c()->step;

    FUN_00196adc(window, 7, step);
    UiLayout_Calc(layout, step);
}
}
