/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C508. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor and slot 3 (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c508.h"
#include "grezzo/class_0063ceb8.h"

Unk63C508::Unk63C508() {
}

Unk63C508::~Unk63C508() {
}

// 0x5F86EC: gives the layout's two picture panes their textures.
extern "C" void FUN_005f86ec(Unk63C508* self, void* left, void* right) {
    ((Unk63CEB8*)FUN_001b87fc(UiLayout_FindWidget(self, "picture_left_pane")))->texture = left;
    ((Unk63CEB8*)FUN_001b87fc(UiLayout_FindWidget(self, "picture_right_pane")))->texture = right;
}
