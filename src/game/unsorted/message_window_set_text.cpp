/* armcc 5.04 b82 NON_MATCHING. */
/* MessageWindow_SetText (0x1D0FC4): lays out one box of a message in the window and hands it to the printer; gives the
 * count of the message's boxes, or -1 if there is no such box. Written from the game's code; mm has no counterpart. */
#include "global.h"
#include "grezzo/class_0063d0f4.h"
#include "grezzo/class_0063d224.h"
#include "grezzo/ui_layouts.h"

#ifdef NON_MATCHING
// Counts a message's boxes as the elements visit it (vtable address point 0x63CFF0).
struct Unk63CFF0 {
    Unk63CFF0() {
        boxes = 1;
    }
    virtual void vfunc_00();

    /* 0x4 */ s32 boxes;
}; // size = 0x8

// UnkMessageElement (grezzo/message_elements.h) as it is called here: slot 4 takes any visitor, and a second argument.
struct Unk1D0FC4Element {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual bool vfunc_10(void* visitor, s32 count);
};

// About 141 words off.
s32 Unk63D0F4::SetText(s32 textId, s32 box) {
    s8 speeds[] = { 1, 3, 3, 3, 3, 3, 3, 3, 3, 3, 1, 1, 3, 1 }; // the printer's speed by language
    MessageMgr* mgr = MessageMgr_Get();
    Unk63D224* set = (Unk63D224*)mgr->messageSet;
    s32 boxes;
    s32 i;
    u32 j;

    unk_410 = 0;
    choiceIndex = 0;
    for (i = 0; i < 5; i++) {
        UiWidgetPlace_SetVisible(&((UiWidget*)digits[i])->place, false);
    }
    UiWidget_SetVisible(&((UiWidget*)itemIcon)->place, false);
    UiWidget_SetVisible(&((UiWidget*)branchArrow)->place, false);
    UiWidget_SetVisible(&((UiWidget*)digitsBase)->place, false);

    this->textId = textId;
    FUN_001d86a4(mgr, printer.unk_40);
    FUN_001d8698(mgr, printer.unk_44);

    if (!set->Parse(textId, mgr->language, (UnkMessageValues*)mgr) && !FUN_001b89ac(set, L"")) {
        return -1;
    }

    {
        Unk63CFF0 counter;

        for (j = 0; j < set->vfunc_00(); j++) {
            ((Unk1D0FC4Element*)set->vfunc_04(j))->vfunc_10(&counter, 0);
        }
        boxes = counter.boxes;
    }
    if (boxes <= box) {
        return -1;
    }

    page.source = set;
    page.unk_0C = 0;
    page.first = -1;
    page.count = 0;
    {
        s32 count = set->vfunc_00();

        for (i = 0; i < count; i++) {
            if (page.unk_0C == box) {
                if (page.first < 0) {
                    page.first = i;
                }
                page.count++;
            }
            ((Unk1D0FC4Element*)set->vfunc_04(i))->vfunc_10(&page.vtable2, 0);
            if (page.unk_0C > box) {
                break;
            }
        }
    }

    FUN_001c4b40(element, set->unk_45);
    element->style.unk_24 = 1;
    element->style.unk_28 = 0;
    element->style.unk_2C = 1;
    element->style.color = unk_43C;
    element->style.vertical = 3;
    element->style.spacing = FUN_00196c24(mgr->language) ? 1 : 0;
    if (unk_3F0 == 3) {
        element->style.vertical = 4;
    }
    element->style.texture = NULL;
    element->style.texture2 = NULL;
    element->style.unk_F0[0] = 1;
    FUN_00195e78(element, (Unk63D224*)&page);
    element->style.unk_F0[1] = unk_43C != 9;
    unk_418 = 11;

    FUN_001d81b0(&printer, (Unk63D0F4Listener*)this, unk_174, &page, FUN_001d8730(element));
    printer.speed = speeds[mgr->language];

    if (set->unk_46) {
        UiAnimPlayer_Play((struct UiAnimPlayer*)players[1], (struct UiAnim*)anims[8], 0, 0.0f);
    }
    return boxes;
}
#endif
