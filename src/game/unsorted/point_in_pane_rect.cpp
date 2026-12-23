/* armcc 5.04 b82 matched TU. */
/* FUN_00611130 (0x611130): places a point from 0 to 1 in the rectangle of the pane at +0x258. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk611130Pane {
    /* 0x00 */ char unk_00[0x2C];
    /* 0x2C */ f32 left;
    /* 0x30 */ f32 top;
    /* 0x34 */ f32 right;
    /* 0x38 */ f32 bottom;
} Unk611130Pane;

typedef struct Unk611130Point {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Unk611130Point;

typedef struct Unk611130 {
    /* 0x000 */ char unk_000[0x258];
    /* 0x258 */ Unk611130Pane* pane;
} Unk611130;

extern "C" {

void FUN_00611130(Unk611130* self, const Unk611130Point* in, Unk611130Point* out) {
    Unk611130Pane* pane = self->pane;

    out->x = pane->left + (pane->right - pane->left) * in->x;
    out->y = pane->top + (pane->bottom - pane->top) * in->y;
}
}
