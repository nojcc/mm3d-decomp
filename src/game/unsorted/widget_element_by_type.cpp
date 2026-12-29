/* armcc 5.04 b82 matched TU. */
/* FUN_0017e938 (0x17E938): a widget's element when its type is 3, else NULL. FUN_001b87fc (0x1B87FC): the same for
 * the types 4 to 7. Written from the game's code. */
#include "global.h"

extern "C" {

UiElement* FUN_0017e938(UiWidget* widget) {
    UiElement* element = (widget != NULL) ? widget->element : NULL;

    if ((element != NULL) && (element->type != 3)) {
        element = NULL;
    }
    return element;
}

UiElement* FUN_001b87fc(UiWidget* widget) {
    UiElement* element;

    if (widget == NULL) {
        return NULL;
    }
    element = widget->element;
    if (element == NULL) {
        return NULL;
    }
    if (element->type < 4) {
        return NULL;
    }
    if (element->type > 7) {
        return NULL;
    }
    return element;
}
}
