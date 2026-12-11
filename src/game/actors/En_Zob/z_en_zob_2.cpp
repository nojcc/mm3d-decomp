/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Zob/z_en_zob.c.
 * func_80BA0318 in its own unit so it does not reschedule the matched functions in z_en_zob.cpp.
 * func_80B9FC70 inlines, and EnZob_ChangeAnim takes the morph frames. */
#include "game/actors/En_Zob/z_en_zob.h"

extern "C" {

#ifdef NON_MATCHING
// 17 words off, same size. this stays in r5 and the 0xB00 base in r4; the game keeps this in r4.
void func_80BA0318(EnZob* self, PlayState* play) {
    Message_DisplayOcarinaStaff(play, OCARINA_ACTION_DEMONSTRATE_EVAN_PART1_FIRST_HALF);
    self->unk_304 = 4;
    EnZob_ChangeAnim(self, ENZOB_ANIM_0, ANIMMODE_LOOP, -5.0f);
    self->actionFunc = func_80BA005C;
    if (self->csIdIndex != -1) {
        if (CutsceneManager_GetCurrentCsId() == self->csIdList[self->csIdIndex]) {
            CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
        }
        self->csIdIndex = -1;
    }
    self->csIdIndex = 1;
}
#endif
}
