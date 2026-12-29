// What FUN_00198838 (0x198838) applies to a layout: one member of an animation player's group (FUN_0017ffd4). Written
// from the game's code.
#ifndef MM3D_UNK_198838_H
#define MM3D_UNK_198838_H

#include "global.h"
#include "z3Dlayout.h"

struct Unk198838Data {
    /* 0x0 */ u16 unk_0; // the layout's entry it applies to
    /* 0x2 */ char unk_2[0x4];
    /* 0x6 */ u8 unk_6; // the low two bits choose the applier
};

struct Unk198838 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk198838Data* unk_4;
};

extern "C" {
void FUN_001bb9b0(Unk198838* self, UiWidget* widget, UiWidgetPlace* place, f32 frame); // 0x1BB9B0
void FUN_001bbff8(Unk198838* self, UiWidget* widget, UiWidgetPlace* place, f32 frame); // 0x1BBFF8
void FUN_001bb240(Unk198838* self, UiWidget* widget, UiWidgetPlace* place, f32 frame); // 0x1BB240
void FUN_001bc80c(Unk198838* self, UiWidget* widget, UiWidgetPlace* place, f32 frame); // 0x1BC80C
}

#endif
