/* armcc 5.04 b82 matched TU. */
/* FUN_005f0b38 (0x5F0B38): moves its cursor to a row, counted from the end of its list. Written from the game's code.
 */
#include "global.h"
#include "z3Dlayout.h"
#include "grezzo/ui_layouts.h"
#include "grezzo/class_0063ab30.h"

typedef struct Unk5F0B38 {
    /* 0x000 */ UiLayout layout;
    /* 0x16C */ u32 unk_16C;
    /* 0x170 */ char unk_170[0x18];
    /* 0x188 */ UiWidget* root;
    /* 0x18C */ char unk_18C[0x98];
    /* 0x224 */ UiAnimPlayer* player;
    /* 0x228 */ char unk_228[0x9C];
    /* 0x2C4 */ s32 current;
    /* 0x2C8 */ s32 index;
    /* 0x2CC */ char unk_2CC[0x4];
    /* 0x2D0 */ s32 count;
    /* 0x2D4 */ s32 top;
} Unk5F0B38;

extern "C" {

void FUN_005f0b38(Unk5F0B38* self, s32 index) {
    s32 offset;

    if ((u32)index < 5) {
        self->index = index;
        if (self->current == index) {
            UiWidget_SetVisible(&(FUN_0013be58(self->root, "icon_link"))->place, true);
            UiAnimPlayer_SetAnim(self->player, NULL);
        } else {
            UiWidget_SetVisible(&(FUN_0013be58(self->root, "icon_link"))->place, false);
            s32 top = self->top;
            s32 count = self->count;

            offset = top + 2;
            if (count >= 4) {
                if (count + top < 3) {
                    if (top <= -3) {
                        offset = 0;
                    }
                } else if (top > -3) {
                    offset = 5 - count;
                } else {
                    offset = 0;
                }
            }
            index = 5 - index - offset - 1;
            UiAnimPlayer_SetAnim(self->player, UiLayout_FindAnim(&self->layout, "switch_icon_link_anim"));
            UiAnimPlayer_SetFrame(self->player, index);
        }
    }
}
}
