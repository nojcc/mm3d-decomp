/* armcc 5.04 b82 matched TU. */
/* UiDialogLayout, the class at vtable 0x63CA20 (include/z3Dui.h): the touch screen's prompts. No assert string names
 * the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. Its key function, slot 0,
 * is not defined here, so this file does not emit the vtable. vfunc_20 clears the widgets, players and animations
 * slot 7 finds by name, and the fields after them. */
#include "global.h"

void UiDialogLayout::vfunc_20() {
    s32 i;

    for (i = 0; i < 6; i++) {
        unk_17C[i] = NULL;
    }
    for (i = 0; i < 3; i++) {
        players[i] = NULL;
    }
    for (i = 0; i < 22; i++) {
        anims[i] = NULL;
    }
    unk_214 = 0;
    unk_215 = 0;
    unk_178 = NULL;
    unk_1F8 = NULL;
    unk_1FC = NULL;
    unk_174 = 0;
    unk_175 = 0;
    unk_176 = 0;
    unk_200 = 0;
    unk_204 = 0;
    unk_208 = 0;
    unk_20C = 0;
    unk_210 = 0.0f;
    unk_216 = 0;
    unk_217 = 0;
}
