/* armcc 5.04 b82 matched TU. */
/* FUN_005f84d4 (0x5F84D4): places its bar and sets its length from a value and its most. Written from the game's code.
 */
#include "global.h"
#include "z3Dlayout.h"

typedef struct Unk5F84D4 {
    /* 0x000 */ UiLayout layout;
    /* 0x16C */ u32 unk_16C;
    /* 0x170 */ char unk_170[0x4];
    /* 0x174 */ UiWidget* bar;
    /* 0x178 */ UiAnimPlayer* player;
    /* 0x17C */ f32 height;
} Unk5F84D4;
static inline void UiWidget_SetY(UiWidgetPlace* place, f32 y) {
    if (place->translate.y != y) {
        place->translate.y = y;
        place->flags |= 0x200;
        place->activeFlags &= ~0x200;
        if (y == 0.0f) {
            place->activeFlags |= 0x200;
        }
    }
}

extern "C" {

void FUN_005f84d4(void* arg0, f32 value, f32 max) {
    Unk5F84D4* self = (Unk5F84D4*)arg0;
    UiWidgetPlace* place = &self->bar->place;

    if (max != 0.0f) {
        UiWidget_SetY(place, value / max * self->height);
        UiAnimPlayer_SetFrame(self->player, 1.0f / max);
    } else {
        UiWidget_SetY(place, 0.0f);
        UiAnimPlayer_SetFrame(self->player, 1.0f);
    }
}
}
