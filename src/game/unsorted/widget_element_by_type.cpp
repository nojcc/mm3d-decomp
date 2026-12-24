/* armcc 5.04 b82 matched TU. */
/* FUN_0017e938 (0x17E938): a widget's element when its type is 3, else NULL. FUN_001b87fc (0x1B87FC): the same for
 * the types 4 to 7. Written from the game's code. */
#include "global.h"

typedef struct Unk17E938 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u16 type;
} Unk17E938;

extern "C" {

Unk17E938* FUN_0017e938(UiWidget* widget) {
    Unk17E938* element = (widget != NULL) ? (Unk17E938*)widget->element : NULL;

    if ((element != NULL) && (element->type != 3)) {
        element = NULL;
    }
    return element;
}

Unk17E938* FUN_001b87fc(UiWidget* widget) {
    Unk17E938* element;

    if (widget == NULL) {
        return NULL;
    }
    element = (Unk17E938*)widget->element;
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
