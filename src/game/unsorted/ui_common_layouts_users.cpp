/* armcc 5.04 b82 matched TU. */
/* Functions that make, update or draw gUiCommonLayouts' last layout (index 48), or make them all (include/z3Dlayout.h).
 * No assert string names the file. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

extern "C" {

void FUN_00107250(void) {
    UiLayout* layout = UiCommonLayouts::Get().GetLayout(48);

    if (layout != NULL) {
        UiLayout_Calc(layout, 1.0f / 30.0f);
    }
}

#ifdef NON_MATCHING
// The game tests layout and its flag with two branches; b82 predicates the flag test (an &&, nested ifs and early
// returns all give the same).
void FUN_00111104(void) {
    UiLayout* layout = UiCommonLayouts::Get().GetLayout(48);

    if (layout != NULL && (layout->root.place.flags & UI_WIDGET_VISIBLE)) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), layout, 3, 0);
    }
}
#endif

#ifdef NON_MATCHING
// The game keeps the names in r6 and gUiCommonLayouts in r7; b82 swaps them.
void FUN_0012c744(void) {
    LayoutManager& layoutMgr = LayoutManager::Get();
    s32 i;

    for (i = 0; i < 48; i++) {
        gUiCommonLayouts[i] = layoutMgr.Create(layoutMgr.project.FindId(D_006567F0[i]), LAYOUT_CREATE_FLAGS);
    }
}
#endif

void FUN_0012c7dc(void) {
    LayoutManager& layoutMgr = LayoutManager::Get();

    gUiCommonLayouts[48] = layoutMgr.Create(layoutMgr.project.FindId(D_006567F0[48]), LAYOUT_CREATE_FLAGS);
    UiWidget_Hide(&gUiCommonLayouts[48]->root.place);
}
}
