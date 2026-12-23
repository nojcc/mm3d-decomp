/* armcc 5.04 b82 matched TU. */
/* FUN_005f3b8c (0x5F3B8C): shows or hides two widgets. Written from the game's code. */
#include "grezzo/ui_layouts.h"

typedef struct Unk5F3B8CWidget {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ UiWidgetPlace place;
} Unk5F3B8CWidget;

typedef struct Unk5F3B8C {
    /* 0x000 */ char unk_000[0x184];
    /* 0x184 */ Unk5F3B8CWidget* unk_184;
    /* 0x188 */ Unk5F3B8CWidget* unk_188;
} Unk5F3B8C;

extern "C" {

s32 FUN_005f3b8c(Unk5F3B8C* self, s32 visible) {
    UiWidgetPlace* place = &self->unk_188->place;

    if (visible) {
        UiWidget_SetVisible(place, true);
        UiWidget_SetVisible(&self->unk_184->place, true);
    } else {
        UiWidget_SetVisible(place, false);
        UiWidget_SetVisible(&self->unk_184->place, false);
    }
}
}
