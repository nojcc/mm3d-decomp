/* armcc 5.04 b82 matched TU. */
/* LayoutManager (include/z3Dlayout.h). The assert strings name its file LayoutManager.cpp (LOC_LayoutManager_cpp_139
 * and _144). No zeldaret counterpart. The destructor is not defined here, so this file does not emit the vtable. */
#include "global.h"

UiLayout* LayoutManager::Create(u32 id, u32 flags) {
    return unk_3C.FUN_0013bb04(id, flags);
}

void LayoutManager::Destroy(UiLayout* layout) {
    unk_3C.FUN_001daaf8(layout);
}
