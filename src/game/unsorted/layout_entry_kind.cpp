/* armcc 5.04 b82 matched TU. */
/* FUN_00169e74 (0x169E74): a widget's kind (UiWidget, include/z3Dlayout.h), by which of its fields is set: 0 for one
 * with children, 1 for one that stands for a layout (UiLayout's test in ui_layout.cpp), 2 for a halfword at +0x24 other
 * than 0xFFFF, 3 for one with an element, else 0. Eight places call it. Written from the game's code: no zeldaret
 * counterpart. No assert string names the file, so the name is a placeholder. */
#include "grezzo/class_0063ab30.h"

extern "C" {

s32 FUN_00169e74(UiWidget* widget) {
    if (widget->children != NULL) {
        return 0;
    }
    if (widget->layout != NULL) {
        return 1;
    }
    if (widget->unk_024 != 0xFFFF) {
        return 2;
    }
    if (widget->element != NULL) {
        return 3;
    }
    return 0;
}
}
