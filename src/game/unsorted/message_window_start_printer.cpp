/* armcc 5.04 b82 NON_MATCHING. */
/* MessageWindow_StartPrinter (0x1D1B6C): starts printing the window's message, with its item's icon if it has one; a
 * stray fairy's has its temple's colour. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063d0f4.h"
#include "grezzo/class_0063d224.h"
#include "grezzo/ui_layouts.h"

extern "C" {

#ifdef NON_MATCHING
#define ITEM_STRAY_FAIRIES 0x77 // mm's

// Colours a widget, unless it has the colour: the channels' changed bits, and in activeFlags whether each is the
// default. 0x1DA244 has the same code (0x1DA708 to 0x1DA7D0).
static void UiWidgetPlace_SetColor(UiWidgetPlace* place, const Color_RGBAf* color) {
    if ((place->alpha != color->a) || (place->color.x != color->r) || (place->color.y != color->g) ||
        (place->color.z != color->b)) {
        place->color.x = color->r;
        place->color.y = color->g;
        place->color.z = color->b;
        place->alpha = color->a;
        place->flags |= UI_WIDGET_COLOR_CHANGED;
        place->activeFlags &= ~UI_WIDGET_COLOR_CHANGED;
        if (color->r == 1.0f) {
            place->activeFlags |= UI_WIDGET_RED_CHANGED;
        }
        if (color->g == 1.0f) {
            place->activeFlags |= UI_WIDGET_GREEN_CHANGED;
        }
        if (color->b == 1.0f) {
            place->activeFlags |= UI_WIDGET_BLUE_CHANGED;
        }
        if (color->a == 1.0f) {
            place->activeFlags |= UI_WIDGET_ALPHA_CHANGED;
        }
    }
}

// About 116 words off.
void MessageWindow_StartPrinter(Unk63D0F4* window) {
    MessageMgr* mgr;
    Unk63D224* message;

    MessagePrinter_Start(&window->printer);
    mgr = MessageMgr_Get();
    message = (Unk63D224*)mgr->messageSet;
    window->printer.unk_55 = message->unk_47;
    window->printer.unk_57 = message->unk_46;
    window->printer.instant = message->unk_48;
    UiWidget_Show(&window->root.place);
    if (window->state != 18) {
        window->state = 3;
    }
    UiWidget_SetVisible(&((UiWidget*)window->itemIcon)->place, false);

    if (window->itemId < 219) {
        struct UiLayout* layout;
        UiWidget* number;
        Color_RGBAf color;

        UiWidget_SetVisible(&((UiWidget*)window->itemIcon)->place, true);
        layout = ((UiWidget*)window->itemIcon)->layout;
        number = (UiWidget*)UiLayout_FindWidget(layout, "icon_number");
        UiWidget_SetVisible(&number->place, false);
        FUN_001d746c((ItemIcon*)layout, window->itemId);

        color = D_0061FA38;
        if (window->itemId == ITEM_STRAY_FAIRIES) {
            s32 index = 0;

            switch (window->play->sceneNum) {
                case SCENE_HAKUGIN:
                case SCENE_HAKUGIN_BS:
                    index = 1;
                    break;
                case SCENE_MITURIN:
                case SCENE_MITURIN_BS:
                    index = 2;
                    break;
                case SCENE_SEA:
                case SCENE_SEA_BS:
                    index = 3;
                    break;
                case SCENE_INISIE_N:
                case SCENE_INISIE_R:
                case SCENE_INISIE_BS:
                    index = 4;
                    break;
            }
            color.r = D_0063DCA8[index].r * (1.0f / 255.0f);
            color.g = D_0063DCA8[index].g * (1.0f / 255.0f);
            color.b = D_0063DCA8[index].b * (1.0f / 255.0f);
        }
        UiWidgetPlace_SetColor(&((UiWidget*)window->itemIcon)->place, &color);
    }

    FUN_001d7540(window, 0.0f);
}
#endif
}
