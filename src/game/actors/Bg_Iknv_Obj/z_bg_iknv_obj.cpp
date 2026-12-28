/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Iknv_Obj/z_bg_iknv_obj.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits: each type's
 * model is func_003B9C2C(actor, play, 10/7/12, 1) where mm's dList is a display list; the meshes are
 * FUN_00334434(actor, play, 1/3) where mm's are object_iknv_obj_Colheader_0119D4/_012CA4; the waterwheel also sets
 * ACTOR_FLAG_DRAW_CULLING_DISABLED. mm's BgIknvObj_DoNothing and BgIknvObj_UpdateRaisedDoor are FUN_0058c25c and
 * FUN_00288524, bare returns. BgIknvObj_Destroy also frees the model (func_0048E654) for every type and, for Sakon's
 * door, stops the actor's cutscene if it is playing and clears WEEKEVENTREG_58_80; it is written as a switch whose
 * Sakon's door case falls through to the raised door's. BgIknvObj_UpdateWaterwheel turns the wheel by 200 a frame
 * (mm's 0x64) and plays the door sound at cutscene frame 2243 (mm's 1495, for 30 frames a second).
 * func_80BD7E0C is static because MM3D inlines it.
 * BgIknvObj_Init reaches the actor through thisx throughout, and takes play as play2, with mm's usual alias where mm's
 * own has `s32 pad;`: play2 goes to every call that takes play whole.
 * FUN_00473684 is mm's BgIknvObj_Update, unchanged. */
#include "game/actors/Bg_Iknv_Obj/z_bg_iknv_obj.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words off: the game writes the waterwheel's collision mass from r2, this from r1.
void BgIknvObj_Init(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    BgIknvObj* self = (BgIknvObj*)thisx;
    CollisionHeader* colHeader = NULL;

    Actor_SetScale(thisx, 0.1f);
    self->actionFunc = FUN_0058c25c;
    switch (thisx->params & 0xF) {
        case IKNV_OBJ_WATERWHEEL:
            self->model = func_003B9C2C(thisx, play2, 10, 1);
            self->actionFunc = BgIknvObj_UpdateWaterwheel;
            thisx->flags |= ACTOR_FLAG_FREEZE_EXCEPTION;
            thisx->flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED | ACTOR_FLAG_DRAW_CULLING_DISABLED;
            break;

        case IKNV_OBJ_RAISED_DOOR:
            self->model = func_003B9C2C(thisx, play2, 7, 1);
            DynaPolyActor_Init(&self->dyna, 0);
            CollisionHeader_GetVirtual(FUN_00334434(thisx, play2, 1), &colHeader);
            self->dyna.bgId = DynaPoly_SetBgActor(play2, &play->colCtx.dyna, thisx, colHeader);
            self->actionFunc = FUN_00288524;
            thisx->world.pos.y = thisx->home.pos.y + 120.0f;
            break;

        case IKNV_OBJ_SAKON_DOOR:
            self->model = func_003B9C2C(thisx, play2, 12, 1);
            self->actionFunc = BgIknvObj_UpdateSakonDoor;
            DynaPolyActor_Init(&self->dyna, 0);
            CollisionHeader_GetVirtual(FUN_00334434(thisx, play2, 3), &colHeader);
            self->dyna.bgId = DynaPoly_SetBgActor(play2, &play->colCtx.dyna, thisx, colHeader);
            Collider_InitAndSetCylinder(play2, &self->collider, thisx, &sBgIknvObjCylinderInit);
            Collider_UpdateCylinder(thisx, &self->collider);
            thisx->colChkInfo.mass = MASS_IMMOVABLE;
            CLEAR_WEEKEVENTREG(WEEKEVENTREG_51_10);
            Actor_SetFocus(thisx, IREG(88));
            break;

        default:
            Actor_Kill(thisx);
            return;
    }
}
#endif

#ifdef NON_MATCHING
// 3 words off, one of them the Collider_DestroyCylinder call armlink inlines to mov r0, #1: for
// DynaPoly_DeleteBgActor the game sets r0 (play) before r1 (&play->colCtx.dyna), armcc after. mm's nested ifs, with
// the model freed on each path: 11 off.
void BgIknvObj_Destroy(Actor* thisx, PlayState* play) {
    BgIknvObj* self = (BgIknvObj*)thisx;

    switch (IKNV_OBJ_TYPE(self)) {
        case IKNV_OBJ_SAKON_DOOR:
            Collider_DestroyCylinder(play, &self->collider);
            CLEAR_WEEKEVENTREG(WEEKEVENTREG_51_10);
            if (CutsceneManager_GetCurrentCsId() == self->dyna.actor.csId) {
                CutsceneManager_Stop(self->dyna.actor.csId);
                CLEAR_WEEKEVENTREG(WEEKEVENTREG_58_80);
            }
            // fallthrough
        case IKNV_OBJ_RAISED_DOOR:
            DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
            break;
    }
    func_0048E654(&self->model);
}
#endif

#ifdef NON_MATCHING
// 21 words off, register allocation: the game keeps self in r0 for the rotation and loads gCommonData's address into
// r1, and swaps r0/r1 in the curFrame compare.
void BgIknvObj_UpdateWaterwheel(BgIknvObj* self, PlayState* play) {
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_IKANA_SPRING_RESTORED)) {
        self->dyna.actor.shape.rot.z -= 200;
        FUN_004b1588(&self->dyna.actor);
        Actor_PlaySfx_Flagged(&self->dyna.actor, NA_SE_EV_WOOD_WATER_WHEEL);
    }

    if ((play->csCtx.state != CS_STATE_IDLE) && (gCommonData.sceneLayer == 1) && (play->csCtx.scriptIndex == 4) &&
        (play->csCtx.curFrame == 2243)) {
        Audio_PlaySfx_2(NA_SE_EV_DOOR_UNLOCK);
    }
}
#endif

#ifdef NON_MATCHING
// func_80BD7ED8 13 words off: play and the target yaw are in r5 and r6 the other way round. func_80BD7FDC 3 words off:
// the game loads func_80BD7F4C into r2 and the week event base into r0 before it stores the action, where
// this loads the action into r0 and the base after the store. func_80BD7F4C 4 words off, same length: the action
// pointer and the cleared home.rot.x are written from r0, where the game writes both from r1.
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

void func_80BD7F4C(BgIknvObj* self, PlayState* play) {
    if (CURRENT_TIME > CLOCK_TIME(19, 30)) {
        self->actionFunc = func_80BD7ED8;
    }
    if ((self->dyna.actor.home.rot.x == 1) && !CHECK_WEEKEVENTREG(WEEKEVENTREG_58_80)) {
        CutsceneManager_Stop(self->dyna.actor.csId);
        self->dyna.actor.home.rot.x = 0;
    }
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}
#endif

// 0x473644, mm's BgIknvObj_Draw by the draw slot of the actor's profile (0x65D9CC): draws the model with a
// copy of the actor's matrix.
void FUN_00473644(Actor* thisx, PlayState* play) {
    BgIknvObj* self = (BgIknvObj*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

void FUN_00473684(Actor* thisx, PlayState* play) {
    BgIknvObj* self = (BgIknvObj*)thisx;

    self->actionFunc(self, play);
}
}
