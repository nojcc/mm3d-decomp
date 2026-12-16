/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63A478 (include/grezzo/class_0063a478.h). No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is not defined here, so this file
 * does not emit the vtable. */
#include "grezzo/class_0063a478.h"

void Unk63A478::DrawCursor() {
    if (unk_14 != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), unk_14, 4, 0);
    }
    if (unk_10 != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), unk_10, 5, 0);
    }
    if (unk_0C != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), unk_0C, 2, 0);
    }
}

int Unk63A478::vfunc_2C(UiScreenContext* context) {
    UiLayout_Calc(unk_0C, 1.0f / 30.0f);
    UiLayout_Calc(unk_14, 1.0f / 30.0f);
    UiLayout_Calc(unk_10, 1.0f / 30.0f);
    if (context->owner != NULL && context->owner->gameState != NULL && context->owner->gameState->unk_13D == 4) {
        Play_UiUpdated(context->owner->gameState);
    }
    return !FUN_005f8934(unk_0C) && !FUN_005f445c(unk_10);
}

void Unk63A478::vfunc_30(UiScreenContext* context) {
    LayoutManager& layoutMgr = LayoutManager::Get();

    if (unk_10 != NULL) {
        layoutMgr.Destroy(unk_10);
    }
}
