/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Moon_Stone/z_obj_moon_stone.c.
 * func_80C06870. `this` is `self`. MM3D's: the actor goes only when bit 0x20 of unk_12CB is set (0x4E5F2C); without it
 * the cutscene is queued and FUN_004e7804 becomes the action, which is called at once (0x4E5F6C to 0x4E5F80).
 * Without the bit the cutscene is also queued when no message closes (0x4E5F48 to 0x4E5F60). */
#include "game/actors/Obj_Moon_Stone/z_obj_moon_stone.h"

extern "C" {

#ifdef NON_MATCHING
// 11 words off: the registers of the actor and of the save data are the other way round.
void func_80C06870(ObjMoonStone* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_DONE) && Message_ShouldAdvance(play)) {
        SET_WEEKEVENTREG(WEEKEVENTREG_74_40);
        if (!(gCommonData.save.unk_12CB & 0x20)) {
            CutsceneManager_Queue(self->actor.csId, 1);
            self->actionFunc = FUN_004e7804;
            FUN_004e7804(self, play);
        } else {
            Actor_Kill(&self->actor);
        }
    }
    if (!(gCommonData.save.unk_12CB & 0x20)) {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
#endif
}
