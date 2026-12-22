/* armcc 5.04 b82 matched TU. */
/* FUN_005f7f64 (0x5F7F64): shows or hides one of its widgets through its alpha. Written from the game's code. */
#include "global.h"
#include "z3Dlayout.h"

struct Unk5F7F64 {
    /* 0x000 */ char unk_000[0x1B0];
    /* 0x1B0 */ UiWidget* widgets[8];
}; // size = 0x1D0

static inline void SetAlpha(UiWidgetPlace* place, f32 alpha) {
    if (place->alpha != alpha) {
        place->alpha = alpha;
        place->flags |= 0x4000000;
        place->activeFlags &= ~0x4000000;
        if (alpha == 1.0f) {
            place->activeFlags |= 0x4000000;
        }
    }
}

extern "C" {

void FUN_005f7f64(Unk5F7F64* self, s32 i, s32 visible) {
    SetAlpha(&self->widgets[i]->place, visible ? 1.0f : 0.0f);
}
}
