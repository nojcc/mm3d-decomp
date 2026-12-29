/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fsn/z_en_fsn.c.
 * FUN_003ce5cc, mm's EnFsn_SetupDeterminePrice. `this` is `self`. MM3D changes to the screen UI_SCREEN_9 (0x3CE61C to
 * 0x3CE638), where mm starts a message. */
#include "game/actors/En_Fsn/z_en_fsn.h"
#include "z3Dui.h"

extern "C" {

#ifdef NON_MATCHING
// About 15 words off: the game keeps the screen in s16 across the call (0x3CE620), where armcc uses r5.
void FUN_003ce5cc(EnFsn* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        UiScreenMgr::Get().ChangeScreen(gUiScreens[UI_SCREEN_9]);
        self->actionFunc = FUN_002dcf8c;
    }
}
#endif
}
