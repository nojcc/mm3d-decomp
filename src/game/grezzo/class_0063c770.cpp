/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C770. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor and slot 3 (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c770.h"

Unk63C770::Unk63C770()
    : unk_170(0), unk_171(0), unk_172(0), unk_173(0), unk_174(0), unk_175(0), unk_176(0), unk_500(NULL), widget(NULL),
      layout(NULL) {
}

Unk63C770::~Unk63C770() {
}

void Unk63C770::vfunc_20() {
    if (unk_500 != NULL) {
        unk_500 = NULL;
    }
    if (widget != NULL && layout != NULL) {
        UiWidget_SetLayout(widget, layout);
    }
    layout = NULL;
}
