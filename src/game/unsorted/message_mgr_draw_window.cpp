/* armcc 5.04 b82 matched TU. */
/* MessageMgr_DrawWindow (0x17EA7C): queues the window's two layouts, the first only outside a cutscene for text 0x5E6.
 * Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

extern "C" {

void MessageMgr_DrawWindow(PlayState* play) {
    MessageMgr* mgr = MessageMgr_Get();
    UiLayout* window = (UiLayout*)mgr->window;
    UiLayout* layout = ((UiLayout**)&mgr->window)[1];

    if (!FUN_001df924((MessageWindow*)window)) {
        u16 textId = MessageMgr_Get()->window->textId;

        if (textId != 0x5E6 || !Play_InCsMode(play)) {
            LayoutDrawManager_Draw(LayoutDrawManager_Get(), window, 3, 0);
        }
    }
    LayoutDrawManager_Draw(LayoutDrawManager_Get(), layout, 3, 0);
}
}
