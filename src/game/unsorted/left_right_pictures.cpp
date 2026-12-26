/* armcc 5.04 b82 matched TU. */
/* FUN_001b6b40 (0x1B6B40): gives a layout's left and right picture panes their textures. Its callers are 0x188354 and
 * 0x5A6CB0; the class of the layout is not known. Written from the game's code; no assert string names the file. */
#include "grezzo/class_0063c814.h"
#include "grezzo/class_0063ceb8.h"

extern "C" {

void FUN_001b6b40(UiLayout* self, void* left, void* right) {
    ((Unk63CEB8*)FUN_001b87fc((UiWidget*)UiLayout_FindWidget(self, "picture_left_pane")))->texture = left;
    ((Unk63CEB8*)FUN_001b87fc((UiWidget*)UiLayout_FindWidget(self, "picture_right_pane")))->texture = right;
}
}
