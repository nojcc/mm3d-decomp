/* armcc 5.04 b82 matched TU. */
/* FUN_005f8f44 (0x5F8F44): takes the layouts of its slots away. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063c814.h"

struct Unk5F8F44Item {
    /* 0x000 */ char unk_000[0x3CC];
    /* 0x3CC */ void* widget;
    /* 0x3D0 */ void* layout;
};

struct Unk5F8F44Widget {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ s32 unk_20;
};

struct Unk5F8F44Slot {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ Unk5F8F44Item* item;
    /* 0x08 */ char unk_08[0x20];
    /* 0x28 */ Unk5F8F44Widget* widget;
};

struct Unk5F8F44 {
    /* 0x000 */ char unk_000[0x178];
    /* 0x178 */ u8 unk_178;
    /* 0x179 */ u8 unk_179;
    /* 0x17A */ char unk_17A[0x2];
    /* 0x17C */ Unk5F8F44Slot slots[8];
    /* 0x2DC */ char unk_2DC[0xC4];
    /* 0x3A0 */ s32 unk_3A0;
    /* 0x3A4 */ s32 unk_3A4;
    /* 0x3A8 */ s32 unk_3A8;
    /* 0x3AC */ s32 unk_3AC;
    /* 0x3B0 */ s32 unk_3B0;
    /* 0x3B4 */ s32 unk_3B4;
    /* 0x3B8 */ s32 unk_3B8;
    /* 0x3BC */ s32 unk_3BC;
    /* 0x3C0 */ s32 unk_3C0;
    /* 0x3C4 */ s32 unk_3C4;
    /* 0x3C8 */ s32 unk_3C8;
    /* 0x3CC */ s32 unk_3CC;
    /* 0x3D0 */ s32 unk_3D0;
    /* 0x3D4 */ char unk_3D4[0x100];
    /* 0x4D4 */ s32 unk_4D4;
    /* 0x4D8 */ s32 unk_4D8;
    /* 0x4DC */ s32 unk_4DC;
    /* 0x4E0 */ s32 unk_4E0;
    /* 0x4E4 */ s32 unk_4E4;
};

extern "C" {

void FUN_005f8f44(Unk5F8F44* self) {
    s32 i;

    self->unk_3BC = 0;
    self->unk_3C0 = 0;
    self->unk_3C4 = 0;
    self->unk_3C8 = 0;
    self->unk_3A0 = 0;
    self->unk_3A4 = 0;
    self->unk_3A8 = 0;
    self->unk_3AC = 0;
    self->unk_3B0 = 0;
    self->unk_3B4 = 0;
    self->unk_3B8 = 0;
    for (i = 4; i < 8; i++) {
        Unk5F8F44Slot* slot = &self->slots[i];

        if (slot->widget->unk_20 != 0) {
            UiWidget_SetLayout(slot->item->widget, slot->item->layout);
            UiWidget_SetLayout(slot->widget, NULL);
        }
    }
    self->unk_3CC = 0;
    self->unk_3D0 = 0;
    self->unk_178 = 0;
    self->unk_179 = 0;
    self->unk_4D4 = 0;
    self->unk_4D8 = 0;
    self->unk_4DC = 0;
    self->unk_4E0 = 0;
    self->unk_4E4 = 0;
}
}
