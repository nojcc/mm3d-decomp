/* armcc 5.04 b82 matched TU. */
/* FUN_005f4b30 (0x5F4B30): gives a layout's three buttons what they call. Written from the game's code. */
#include "grezzo/class_0063c814.h"
#include "grezzo/ui_layouts.h"

extern "C" {

void FUN_005f4b30(UiTimeLayout* self, UiButtonListener* listener) {
    self->buttons[0]->listener = listener;
    self->buttons[1]->listener = listener;
    self->buttons[2]->listener = listener;
}
}
