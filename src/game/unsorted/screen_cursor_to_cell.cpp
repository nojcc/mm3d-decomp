/* armcc 5.04 b82 matched TU. */
/* FUN_005a1414 (0x5A1414): moves a screen's cursor to a cell, unless it is there. Written from the game's code; no
 * assert string names the file. */
#include "grezzo/class_0063a0dc.h"

extern "C" {

void FUN_005a1414(Unk63A0DC* self, UiScreenContext* context, s8 column, s8 row, s32 notify) {
    if (self->cell[0] != column || self->cell[1] != row) {
        if (notify) {
            self->vfunc_54(context, self->cell[0], self->cell[1]);
        }
        self->cell[0] = column;
        self->cell[1] = row;
        if (notify) {
            self->vfunc_50(context, self->cell[0], self->cell[1]);
        }
        FUN_005a1674(self, self->vfunc_4C(column, row));
    }
}
}
