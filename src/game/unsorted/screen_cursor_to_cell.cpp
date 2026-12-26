/* armcc 5.04 b82 matched TU. */
/* FUN_005a1414 (0x5A1414): moves a screen's cursor to a cell, unless it is there. FUN_005a1910 (0x5A1910): the
 * same for its second. Written from the game's code; no assert string names the file. */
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

void FUN_005a1910(Unk63A0DC* self, UiScreenContext* context, s8 column, s8 row, s32 notify, s32 place) {
    if (self->unk_1A[0] != column || self->unk_1A[1] != row) {
        if (notify) {
            self->vfunc_54(context, self->unk_1A[0], self->unk_1A[1]);
        }
        self->unk_1A[0] = column;
        self->unk_1A[1] = row;
        if (notify) {
            self->vfunc_50(context, self->unk_1A[0], self->unk_1A[1]);
        }
        if (place) {
            Vec3f* pos = self->vfunc_4C(self->unk_1A[0], self->unk_1A[1]);

            UiWidgetPlace_SetTranslate(&self->cursors[1]->root.place, pos);
        }
    }
}
}
