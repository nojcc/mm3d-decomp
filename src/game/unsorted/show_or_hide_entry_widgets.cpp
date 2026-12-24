/* armcc 5.04 b82 matched TU. */
/* FUN_005f3808 (0x5F3808): shows the entry's widgets, or hides both. Written from the game's code. */
#include "global.h"
#include "grezzo/ui_layouts.h"

typedef struct Unk5F3808W {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ UiWidgetPlace place;
} Unk5F3808W;

typedef struct Unk5F3808 {
    /* 0x000 */ char unk_000[0x170];
    /* 0x170 */ s8 unk_170;
    /* 0x171 */ u8 unk_171;
    /* 0x174 */ Unk5F3808W* unk_174;
    /* 0x178 */ Unk5F3808W* unk_178;
} Unk5F3808;

extern "C" {

void FUN_005f3808(Unk5F3808* self, bool visible) {
    if (visible) {
        FUN_005f350c(self, self->unk_170, 0);
    } else {
        UiWidget_SetVisible(&self->unk_174->place, 0);
        UiWidget_SetVisible(&self->unk_178->place, 0);
    }
    self->unk_171 = visible;
}
}
