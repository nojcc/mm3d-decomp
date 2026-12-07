/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Iknv_Obj/z_bg_iknv_obj.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and CollisionCheck_SetOC as
 * FUN_002130a4; func_80BD7E0C is static because MM3D inlines it. */
#include "game/actors/Bg_Iknv_Obj/z_bg_iknv_obj.h"

extern "C" {

#ifdef NON_MATCHING
// func_80BD7ED8 13 words off: play and the target yaw are in r5 and r6 the other way round. func_80BD7FDC 3 words off:
// the game loads func_80BD7F4C into r2 and the week event base into r0 before it stores the action, where
// this loads the action into r0 and the base after the store.
static s32 func_80BD7E0C(BgIknvObj* self, s16 targetRotation, PlayState* play) {
    self->dyna.actor.shape.yOffset = 0.0f;
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    if (targetRotation != self->dyna.actor.shape.rot.y) {
        Math_SmoothStepToS(&self->dyna.actor.shape.rot.y, targetRotation, 2, 0x64, 0x64);
        self->dyna.actor.world.rot.y = self->dyna.actor.shape.rot.y;
        if ((play->gameplayFrames % 2) != 0) {
            self->dyna.actor.shape.yOffset = 5.0f;
        }
        Actor_PlaySfx_Flagged(&self->dyna.actor, NA_SE_EV_STONEDOOR_OPEN_S);
        return false;
    }
    Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_STONEDOOR_STOP);
    return true;
}

void func_80BD7ED8(BgIknvObj* self, PlayState* play) {
    if (func_80BD7E0C(self, self->dyna.actor.home.rot.y, play)) {
        self->actionFunc = BgIknvObj_UpdateSakonDoor;
        CLEAR_WEEKEVENTREG(WEEKEVENTREG_51_10);
    }
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}

void func_80BD7FDC(BgIknvObj* self, PlayState* play) {
    if (func_80BD7E0C(self, self->dyna.actor.home.rot.y + 0x4000, play)) {
        self->actionFunc = func_80BD7F4C;
        SET_WEEKEVENTREG(WEEKEVENTREG_51_10);
        self->dyna.actor.home.rot.x = 1;
    }
}
#endif
}
