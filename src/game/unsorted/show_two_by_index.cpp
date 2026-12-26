/* armcc 5.04 b82 matched TU. */
/* FUN_00158448 (0x158448): shows the widgets for the previous and the next page while there is one. Written from the
 * game's code; no assert string names the file. */
#include "global.h"

typedef struct Unk158448 {
    /* 0x000 */ char unk_000[0x40];
    /* 0x040 */ UiWidget* previous;
    /* 0x044 */ UiWidget* next;
    /* 0x048 */ char unk_048[0x324];
    /* 0x36C */ s32 count;
    /* 0x370 */ s32 index;
} Unk158448;

extern "C" {

void FUN_00158448(Unk158448* self) {
    bool previous = self->index > 0;
    bool next = self->index + 1 < self->count;

    UiWidgetPlace_SetVisible(&self->previous->place, previous);
    UiWidgetPlace_SetVisible(&self->next->place, next);
}
}
