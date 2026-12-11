/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Iknv_Obj/z_bg_iknv_obj.c.
 * func_80BD8040 in its own unit. func_80BD7CEC is static because the game inlines it.
 * CutsceneManager_IsNext takes 0 and CutsceneManager_Queue takes 1, MM3D's second arguments.
 * The collision call is FUN_002130a4, mm's CollisionCheck_SetOC. */
#include "game/actors/Bg_Iknv_Obj/z_bg_iknv_obj.h"

extern "C" {

void func_80BD7FDC(BgIknvObj* self, PlayState* play); // 0x34251C

static s32 func_80BD7CEC(BgIknvObj* self) {
    if (self->dyna.actor.csId == CS_ID_NONE) {
        return true;
    }
    if (CutsceneManager_GetCurrentCsId() == self->dyna.actor.csId) {
        return true;
    }
    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        return true;
    }
    CutsceneManager_Queue(self->dyna.actor.csId, 1);
    return false;
}

void func_80BD8040(BgIknvObj* self, PlayState* play) {
    if (func_80BD7CEC(self)) {
        self->actionFunc = func_80BD7FDC;
    }
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}
}
