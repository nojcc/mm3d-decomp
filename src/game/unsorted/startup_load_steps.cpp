/* armcc 5.04 b82 matched TU. */
/* Two of the steps FUN_00110eb4 adds to its table; each returns 3. FUN_0011ea34 (0x11EA34) loads the layout project
 * from rom:/layout/Joker.mfpj, which the request at +8 of D_00656B64 reads, sets the message manager's language and
 * loads Joker.gar; the manager is fetched (0x11EAAC) before FUN_001356BC is called (0x11EAB8). FUN_0011ee4c (0x11EE4C)
 * makes the last common layout, calls FUN_0013921c and gives SfxPlayMgr its heap. Written from the game's code. */
#include "global.h"
#include "grezzo/class_00639d78.h"

extern "C" {

s32 FUN_0011ea34(void) {
    LayoutManager& layoutMgr = LayoutManager::Get();
    MessageMgr* msgMgr;

    layoutMgr.FUN_001350fc(D_00656B64.layoutRequest->GetData(), D_00656B64.layoutRequest->GetSize(), D_0072F7F0);
    msgMgr = MessageMgr_Get();
    msgMgr->language = FUN_001356bc();
    layoutMgr.Load(layoutMgr.LoadArchive("Joker.gar"), 0);
    return 3;
}

s32 FUN_0011ee4c(void) {
    UiCommonLayouts::Get().FUN_0012c7dc();
    FUN_0013921c();
    SfxPlayMgr::Get().FUN_00135a6c(&D_0072F8C4);
    return 3;
}
}
