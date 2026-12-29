/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_0012a1e0 (0x12A1E0): shows a message on the hint movie screen's window, at (200, 195), or hides the window for
 * -1. Written from the game's code. */
#include "global.h"
#include "unk_10fe30.h"
#include "grezzo/class_0063c814.h"

extern "C" {

#ifdef NON_MATCHING
// About 5 words off.
// What FUN_0017ea60 returns for the text's layout, as far as this reads it.
typedef struct HintMovieText {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ UiWidget** widgets;
} HintMovieText;

static inline void UiWidget_SetTranslateX(UiWidgetPlace* place, f32 x) {
    if (place->translate.x != x) {
        place->translate.x = x;
        place->flags |= UI_WIDGET_TRANSLATE_X;
        place->activeFlags &= ~UI_WIDGET_TRANSLATE_X;
        if (x == 0.0f) {
            place->activeFlags |= UI_WIDGET_TRANSLATE_X;
        }
    }
}

static inline void UiWidget_SetTranslateY(UiWidgetPlace* place, f32 y) {
    if (place->translate.y != y) {
        place->translate.y = y;
        place->flags |= UI_WIDGET_TRANSLATE_Y;
        place->activeFlags &= ~UI_WIDGET_TRANSLATE_Y;
        if (y == 0.0f) {
            place->activeFlags |= UI_WIDGET_TRANSLATE_Y;
        }
    }
}

void FUN_0012a1e0(Unk10FE30* self, s32 messageId) {
    UiWidgetPlace* place = &self->message->root.place;

    if (messageId != -1) {
        UiAnimPlayer* player = (UiAnimPlayer*)UiLayout_FindPlayer(self->message, "main");
        void* anim = UiLayout_FindAnim(self->message, "open");
        UiWidget* widget;

        if (player->anim != anim || player->frame <= 0.0f || !(place->flags & UI_WIDGET_VISIBLE)) {
            UiAnimPlayer_Play(player, anim, 0, 0.0f);
        }

        FUN_00191e88(UiLayout_FindPlayer(self->message, "switch_plate_player"),
                     UiLayout_FindAnim(self->message, "switch_plate_anim"), 1.0f);

        UiWidget_SetTranslateX(place, 200.0f);
        UiWidget_SetTranslateY(place, 195.0f);
        UiWidget_Show(place);

        widget = (UiWidget*)UiLayout_FindWidget(self->message, "e_text");
        self->text = ((HintMovieText*)FUN_0017ea60((Unk17EA60*)widget->layout))->widgets[0];
        UiWidget_SetMessage(self->message, self->text, messageId, 0, 1, 0, 0);
    } else {
        UiWidget_Hide(place);
    }
}
#endif
}
