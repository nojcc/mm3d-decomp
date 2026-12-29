/* armcc 5.04 b82 matched TU. */
/* FUN_0060ade8 (0x60ADE8): a layout's widget of a name. It goes on into FUN_0060adf0 (layout_widget_find.cpp), as
 * armlink's --branchnop made the branch a NOP; a unit of its own, as armcc would inline that here. Written from the
 * game's code: no zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063ab30.h"

extern "C" UiWidget* FUN_0060ade8(UiLayout* layout, const char* name) {
    return FUN_0060adf0(&layout->root, name);
}
