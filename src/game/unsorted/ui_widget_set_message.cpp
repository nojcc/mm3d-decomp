/* armcc 5.04 b82 NON_MATCHING. */
/* UiWidget_SetMessage (0x169170): sets a text widget's message and how it is written, or hides the widget for -1. The
 * manager is also the object that gives the messages' values. Written from the game's code; no zeldaret counterpart. */
#include "global.h"

// The header's Make uses it, so it comes first.
inline void* operator new(size_t, void* memory) throw() {
    return memory;
}

#include "grezzo/class_0063d224.h"
#include "z3Dlayout.h"

extern "C" {

#ifdef NON_MATCHING
// About 53 words off: the game keeps two of the style's words in float registers.
bool UiWidget_SetMessage(void* self, void* widgetArg, s32 messageId, s32 color, s32 a, s32 b, s32 alignment) {
    UiWidget* widget = (UiWidget*)widgetArg;
    TextElement* element = (TextElement*)widget->element;
    MessageMgr* mgr = MessageMgr_Get();
    Unk63D224* set = (Unk63D224*)mgr->messageSet;

    if (messageId == -1) {
        UiWidget_Hide(&widget->place);
        return true;
    }
    UiWidget_Show(&widget->place);

    if (!set->Parse(messageId, mgr->language, (UnkMessageValues*)mgr) && !FUN_001b89ac(set, L"")) {
        return false;
    }

    element->style.color = color;
    FUN_001c4b40(element, set->unk_45);
    element->style.spacing = FUN_00196c24(mgr->language) ? 1 : 0;
    element->style.unk_2C = a;
    element->style.unk_28 = 0;
    element->style.alignment = alignment;
    element->style.vertical = b == 0 ? 3 : 0;
    FUN_00195e78(element, set);
    return true;
}
#endif
}
