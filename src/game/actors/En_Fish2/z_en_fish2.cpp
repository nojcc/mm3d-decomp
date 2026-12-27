/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fish2/z_en_fish2.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and these MM3D changes:
 * mm's file statics D_80B2B2E0, D_80B2B2E4, D_80B2B2EC and D_80B2B2F4 live in PlayState (unk_CE44, unk_CE48,
 * unk_CE50, unk_CE58), which func_80B28478 reaches through a PlayState pointer the fish keeps; func_80B28478
 * clears unk_2B4, unk_2B6 and then unk_2C4 (mm: unk_2B4, unk_2C4, unk_2B6); func_80B2A094's counters run to 300
 * and 15 and set unk_2B4 to 30 (mm: 200, 10 and 20, frame counts x1.5 for 30 fps); func_80B2A23C raises the
 * camera by 95 and 75 (mm: 90 and 70). FUN_005681b4 (mm's func_80B2913C; placed earlier in an En_Demo_heishi unit
 * for EnDemoheishi_Talk, which has the same code) calls 0x309D74, mm's func_80B28B5C, so it is placed here; that
 * callee is not placed, so the name stays FUN_. func_80B28B5C clears unk_2B4 and unk_2B6, unk_2C4, unk_334,
 * unk_348 and unk_34C, sets unk_34A and then unk_2C8 (mm: unk_2B4, unk_348, unk_2C4, unk_2C8, unk_334, then the
 * copies), and its collider's radius is a float, set from mm's s16 value (the game narrows it to 16 bits before it
 * converts it). */
#include "game/actors/En_Fish2/z_en_fish2.h"

extern "C" {

s32 func_80B28478(EnFish2* self) {
    if (self->unk_2C8 == 0) {
        if ((self->play->unk_CE48 != 0) &&
            ((self->play->unk_CE44 != 1) || (self->unk_350 == NULL) || (self->unk_350->update == NULL)) &&
            (self->unk_2B0 == 0)) {
            self->unk_2B4 = 0;
            self->unk_2B6 = self->unk_2B4;
            self->unk_2C4 = 0;
            func_80B28B5C(self);
            return true;
        }
    } else if ((self->unk_350 == NULL) || (self->unk_350->update == NULL)) {
        self->unk_2B4 = 0;
        self->unk_2B6 = self->unk_2B4;
        self->unk_2C4 = 0;
        func_80B28B5C(self);
        return true;
    }

    return false;
}

void func_80B289DC(EnFish2* self, PlayState* play) {
    WaterBox* waterBox;

    if (self->unk_2B4 != 0) {
        self->unk_348 = 0;
    }

    if (self->unk_348 != 0) {
        if (self->unk_348 > 0) {
            if (self->unk_2D4 < self->actor.world.pos.y) {
                self->actor.velocity.y = self->actor.world.rot.x * 0.001f * -0.1f;
                if (self->actionFunc == func_80B297FC) {
                    self->actor.velocity.y *= 2.0f;
                }
            } else {
                self->unk_348 = 0;
                self->actor.velocity.y = 0.0f;
                self->actor.gravity = 0.0f;
            }
        } else if (BgCheck_GetWaterSurfaceNoBgIdAlt(play, &play->colCtx, self->actor.world.pos.x,
                                                    self->actor.world.pos.z, &self->unk_334, &waterBox)) {
            if ((self->unk_334 != BGCHECK_Y_MIN) && (self->actor.world.pos.y < (self->unk_334 - self->unk_2D8))) {
                self->actor.velocity.y = self->actor.world.rot.x * 0.001f * -0.1f;
                if (self->actionFunc == func_80B297FC) {
                    self->actor.velocity.y *= 2.0f;
                }
            }
        } else {
            self->unk_348 = 0;
            self->actor.velocity.y = 0.0f;
            self->actor.gravity = 0.0f;
        }
    }
}

void FUN_005681b4(EnFish2* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        func_80B28B5C(self);
    }
}

void func_80B2A094(EnFish2* self, PlayState* play) {
    Vec3f subCamEye;

    if (self->unk_2B4 == 0) {
        play->unk_CE48 = 1;
    }

    self->subCamId = CutsceneManager_GetCurrentSubCamId(self->csIdList[0]);

    if (play->unk_CE50 != 0) {
        play->unk_CE50++;
        if (play->unk_CE50 > 300) {
            Actor_Kill(&self->actor);
            CutsceneManager_Stop(self->csIdList[0]);
            return;
        }
    }

    if ((self->unk_350 != NULL) && (self->unk_350->update != NULL)) {
        Math_Vec3f_Copy(&subCamEye, &self->unk_350->world.pos);
        subCamEye.x += Math_SinS(-0x3A98) * 110.0f;
        subCamEye.z += Math_CosS(-0x3A98) * 110.0f;
        Math_Vec3f_Copy(&self->subCamEye, &subCamEye);
        Math_Vec3f_Copy(&subCamEye, &self->unk_350->world.pos);
        subCamEye.x += Math_SinS(-0x3A98) * 10.0f;
        subCamEye.z += Math_CosS(-0x3A98) * 10.0f;
        Math_Vec3f_Copy(&self->subCamAt, &subCamEye);
    }

    Play_SetCameraAtEye(play, self->subCamId, &self->subCamAt, &self->subCamEye);
    if ((self->unk_350 == NULL) || (self->unk_350->update == NULL)) {
        self->unk_350 = NULL;
        self->unk_2B0++;
        if (self->unk_2B0 > 15) {
            self->unk_2B4 = 30;
            self->actionFunc = func_80B2A23C;
        }
    }
}

void func_80B2A23C(EnFish2* self, PlayState* play) {
    Vec3f subCamAt;

    Math_Vec3f_Copy(&subCamAt, &self->actor.world.pos);
    if (play->unk_CE48 == 2) {
        subCamAt.x += (Math_SinS(-0x3A98) * 180.0f);
        subCamAt.y += 95.0f;
        subCamAt.z += Math_CosS(-0x3A98) * 180.0f;
        Math_Vec3f_Copy(&self->subCamEye, &subCamAt);
        Math_Vec3f_Copy(&subCamAt, &self->actor.world.pos);
        subCamAt.y += 75.0f;
        Math_Vec3f_Copy(&self->subCamAt, &subCamAt);
    } else if (play->unk_CE58 != NULL) {
        Math_Vec3f_Copy(&subCamAt, &play->unk_CE58->world.pos);
        subCamAt.x += Math_SinS(-0x3A98) * 110.0f;
        subCamAt.z += Math_CosS(-0x3A98) * 110.0f;
        Math_Vec3f_Copy(&self->subCamEye, &subCamAt);
        Math_Vec3f_Copy(&subCamAt, &play->unk_CE58->world.pos);
        subCamAt.x += Math_SinS(-0x3A98) * 10.0f;
        subCamAt.z += Math_CosS(-0x3A98) * 10.0f;
        Math_Vec3f_Copy(&self->subCamAt, &subCamAt);
    }

    Play_SetCameraAtEye(play, self->subCamId, &self->subCamAt, &self->subCamEye);

    if ((self->unk_2B4 == 0) && (play->unk_CE48 == 3)) {
        play->unk_CE44 = play->unk_CE50 = play->unk_CE48 = 0;
        play->unk_CE58 = NULL;
        CutsceneManager_Stop(self->csIdList[0]);
        Actor_Kill(&self->actor);
    }
}

void func_80B28B5C(EnFish2* self) {
    EnFish2_ChangeAnim(self, FISH2_ANIM_0);
    self->unk_2B4 = 0;
    self->unk_2B6 = self->unk_2B4;
    self->unk_2C4 = 0;
    self->unk_334 = BGCHECK_Y_MIN;
    self->unk_348 = 0;
    self->unk_34C = self->unk_348;
    self->unk_34A = self->actor.world.rot.y;
    self->unk_2C8 = 0;
    self->collider.elements[1].dim.modelSphere.radius = (s16)((s32)((self->unk_330 - 0.01f) * 1000.0f) + 5);
    if (self->collider.elements[1].dim.modelSphere.radius > 15) {
        self->collider.elements[1].dim.modelSphere.radius = 15;
    }
    self->actionFunc = func_80B28C14;
}
}
