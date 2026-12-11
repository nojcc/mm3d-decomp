/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Zob/z_en_zob.c.
 * func_80B9FF20 in its own unit. The ocarina prompt is Evan part 2's second half. func_80B9FC70 is written
 * out: the game inlines it, and it leaves csIdIndex at 2. */
#include "game/actors/En_Zob/z_en_zob.h"

extern "C" {

#ifdef NON_MATCHING
// 10 off, same size. The current cutscene id is moved to r1; the game keeps it in r0.
void func_80B9FF20(EnZob* self, PlayState* play) {
    func_80B9F86C(self);
    if (Message_GetState(&play->msgCtx) == TEXT_STATE_SONG_DEMO_DONE) {
        Message_DisplayOcarinaStaff(play, OCARINA_ACTION_PROMPT_EVAN_PART2_SECOND_HALF);
        self->actionFunc = func_80B9FE5C;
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
