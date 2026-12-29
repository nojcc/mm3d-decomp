/* armcc 5.04 b82 matched TU. */
/* FUN_00158448 (0x158448): shows the widgets for the previous and the next page of a book (include/unk_158448.h) while
 * there is one. FUN_001584f8 (0x1584F8): starts to close it. Written from the game's code; no assert string names the
 * file. */
#include "unk_158448.h"

extern "C" {

void FUN_00158448(Unk158448* self) {
    bool previous = self->index > 0;
    bool next = self->index + 1 < self->count;

    UiWidgetPlace_SetVisible(&self->previous->place, previous);
    UiWidgetPlace_SetVisible(&self->next->place, next);
}
void FUN_001584f8(Unk158448* self) {
    struct Unk63C7E4* books = FUN_00169074();
    bool closed = !FUN_0014649c(FUN_00169074(), self->id);

    if (closed) {
        if (FUN_0015ac18((char*)books)) {
            FUN_00144b40((Unk63C7E4*)books);
        }
        self->state = 0;
        return;
    }
    UiAnimPlayer_Play(self->pagePlayer, self->outAnim, 0, 0.0f);
    if (self->index + 1 < self->count) {
        UiAnimPlayer_Play(self->arrowPlayer, self->arrowOutAnim, 0, 0.0f);
    }
    self->state = 7;
}
}
