/* armcc 5.04 b82 matched TU. */
/* FUN_00198838 (0x198838): applies one animated property to the widget it names, through one of four appliers.
 * Written from the game's code: no zeldaret counterpart. */
#include "grezzo/class_0063ab30.h"
#include "unk_198838.h"

extern "C" {

void FUN_00198838(void* item, void* arg, f32 frame) {
    Unk198838* self = (Unk198838*)item;
    UiWidget* widget = (UiWidget*)FUN_001b41e4((Unk63AB30*)arg, self->unk_4->unk_0);

    if (widget != NULL) {
        UiWidgetPlace* place = &widget->unk_08C; // the block the appliers write

        switch (self->unk_4->unk_6 & 3) {
            case 0:
                FUN_001bb9b0(self, widget, place, frame);
                break;
            case 1:
                FUN_001bbff8(self, widget, place, frame);
                break;
            case 2:
                FUN_001bb240(self, widget, place, frame);
                break;
            case 3:
                FUN_001bc80c(self, widget, place, frame);
                break;
        }
    }
}
}
