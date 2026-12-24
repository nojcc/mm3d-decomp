/* armcc 5.04 b82 matched TU. */
/* FUN_005a3094 (0x5A3094): empties the message window's text. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063c814.h"

typedef struct Unk5A3094Text {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ struct Unk17EA60* text;
} Unk5A3094Text;

typedef struct Unk5A3094Owner {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ struct UiWidget** unk_18;
} Unk5A3094Owner;

extern "C" {

void FUN_005a3094(void) {
    MessageWindow* window = MessageMgr_Get()->window;

    if (FUN_001df924(window) == 0) {
        Unk5A3094Text* widget = (Unk5A3094Text*)UiLayout_FindWidget(window, "e_text");
        Unk5A3094Owner* owner = (Unk5A3094Owner*)FUN_0017ea60(widget->text);

        FUN_005fd8c0(FUN_0017e938(*owner->unk_18), "", -1);
    }
}
}
