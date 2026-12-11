/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Zob/z_en_zob.c.
 * func_80BA005C in its own unit so it does not reschedule the matched functions in z_en_zob.cpp.
 * The candidate list calls this func_80B9FF20; the ocarina prompt is Evan part 1's second half, which is
 * func_80BA005C. func_80B9FC70 is written out: the game inlines it, and it leaves csIdIndex at 2. */
#include "game/actors/En_Zob/z_en_zob.h"

extern "C" {

#ifdef NON_MATCHING
// 10 off, same size. The current cutscene id is moved to r1; the game keeps it in r0.
void func_80BA005C(EnZob* self, PlayState* play) {
    func_80B9F86C(self);
    if (Message_GetState(&play->msgCtx) == TEXT_STATE_SONG_DEMO_DONE) {
        Message_DisplayOcarinaStaff(play, OCARINA_ACTION_PROMPT_EVAN_PART1_SECOND_HALF);
        self->actionFunc = func_80B9FF80;
        if (self->csIdIndex != -1) {
            if (CutsceneManager_GetCurrentCsId() == self->csIdList[self->csIdIndex]) {
                CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
            }
            self->csIdIndex = -1;
        }
        self->csIdIndex = 2;
    }
}
#endif
}
