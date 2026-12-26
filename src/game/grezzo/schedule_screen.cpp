/* armcc 5.04 b82 matched TU. */
/* The Bombers' Notebook's screen (ScheduleScreen, include/z3Dschedule.h; vtable 0x63A3DC): slot 9. No assert string
 * names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

extern "C" void ScheduleScreen_Draw(ScheduleScreen* self, UiScreenContext* context) {
    PlayState* play = context->owner->gameState;

    if (play == NULL || play->unk_13D != 4) {
        return;
    }
    if (self->topBackground != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->topBackground, 2, 0);
    }
    if (self->touchBackground != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->touchBackground, 4, 0);
    }
    if (self->drawTop != NULL) {
        (self->*self->drawTop)(context);
    }
    if (self->drawTouch != NULL) {
        (self->*self->drawTouch)(context);
    }
    if (self->titleBar != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->titleBar, 2, 0);
    }
    if (self->prompt != 0xFF || self->promptState->playing) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->promptLayout, 2, 1);
    }
}
