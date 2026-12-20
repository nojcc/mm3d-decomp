/* armcc 5.04 b82 matched TU. */
/* UiWidget, the layout pane class at vtable 0x63AB10 (include/z3Dlayout.h): its destructor, which takes the widget
 * out of its parent through slot 4. Defining it emits the vtable (_ZTV8UiWidget at 0x63AB08); slot 1, the deleting
 * destructor, is 0 in the game (symbols/vtable_zeros.csv). No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"

UiWidget::~UiWidget() {
    vfunc_10();
}
