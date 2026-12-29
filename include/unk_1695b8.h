// The layout Joker.Main.Pictogram, UiCommonLayouts' 24 to 47: one keeps a widget and an item and shows the item's
// frame of an animation (FUN_001695b8 and FUN_0015a044). No string names the class, so the names are placeholders.
#ifndef MM3D_UNK_1695B8_H
#define MM3D_UNK_1695B8_H

#include "global.h"

typedef struct Unk1695B8Info {
    /* 0x0 */ s32 item;
    /* 0x4 */ s32 unk_4;
    /* 0x8 */ s32 unk_8;
} Unk1695B8Info;

typedef struct Unk1695B8 {
    /* 0x000 */ UiLayout layout;
    /* 0x16C */ u32 unk_16C;
    /* 0x170 */ UiAnimPlayer* player;
    /* 0x174 */ Unk1695B8Info info;
    /* 0x180 */ UiWidget* unk_180; // the widget FUN_001695b8 is given; NULL while the icon is free
} Unk1695B8;

extern "C" {
Unk1695B8* FUN_0015a044(UiWidget* widget, const Unk1695B8Info* info); // 0x15A044: the layout it takes, or NULL
void FUN_001695b8(Unk1695B8* self, UiWidget* widget, const Unk1695B8Info* info); // 0x1695B8
}

#endif
