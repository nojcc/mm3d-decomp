/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sellnuts/z_en_sellnuts.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_80ADC37C first
 * leaves for func_80ADC580 when the scrub's cutscene (unk_366 3) has ended, steps unk_344 by unk_364 scaled by 2/3
 * and rounded for 30 frames a second, waits for unk_368 to reach 28 (mm's 20), checks the path point with
 * FUN_00388524 (mm's EnSellnuts_HasReachedPoint), and passes CutsceneManager_IsNext and CutsceneManager_Queue a
 * second argument (0 and 1). func_80ADCFE8 is static because MM3D inlines it. func_80ADC6D0 closes the
 * window with FUN_001d17fc(MessageMgr_Get()->window, 1) where mm sets msgMode to closing and stateTimer to 4.
 * FUN_00431f90 is mm's EnSellnuts_Destroy by the destroy slot of the actor's profile (0x682F20); MM3D's also frees
 * the skeleton. */
#include "game/actors/En_Sellnuts/z_en_sellnuts.h"

extern "C" {

static f32 func_80ADCFE8(Path* path, s32 arg1, Vec3f* pos, Vec3s* arg3) {
    s32 pad;
    Vec3f sp20;
    Vec3s* points;

    if (path != NULL) {
        points = (Vec3s*)Lib_SegmentedToVirtual(path->points);
        points = &points[arg1];
        sp20.x = points->x;
        sp20.y = points->y;
        sp20.z = points->z;
    }

    arg3->y = Math_Vec3f_Yaw(pos, &sp20);
    arg3->x = Math_Vec3f_Pitch(pos, &sp20);
    return sp20.y - pos->y;
}

void func_80ADC37C(EnSellnuts* self, PlayState* play) {
    Vec3s sp30;
    f32 sp2C;

    self->actor.velocity.y = 0.0f;
    self->actor.gravity = 0.0f;
    if (self->path != NULL) {
        if ((self->unk_366 == 3) && (CutsceneManager_GetCurrentCsId() == -1)) {
            self->actionFunc = func_80ADC580;
            return;
        }
        sp2C = func_80ADCFE8(self->path, self->unk_334, &self->actor.world.pos, &sp30);
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            sp30.y = self->actor.wallYaw;
        }
        Math_SmoothStepToS(&self->actor.world.rot.y, sp30.y, 0xA, 0x12C, 0);
        self->actor.shape.rot.y = self->actor.world.rot.y;
        self->unk_342 = 0x1000;
        self->unk_344 +=
            (self->unk_364 > 0) ? (s32)(self->unk_364 * 2.0f / 3.0f + 0.5f) : (s32)(self->unk_364 * 2.0f / 3.0f - 0.5f);
        self->actor.world.rot.x = -sp30.x;
        if (FUN_00388524(&self->actor, self->path, self->unk_334) && (sp2C < 500.0f)) {
            if (self->unk_334 >= (self->path->count - 1)) {
                CutsceneManager_Stop(self->csId);
                self->actionFunc = func_80ADC580;
            } else {
                self->unk_334++;
            }
        }
    } else if (self->actor.playerHeightRel > 500.0f) {
        CutsceneManager_Stop(self->csId);
        self->actionFunc = func_80ADC580;
    }

    Math_ApproachF(&self->actor.speed, 2.0f, 0.2f, 1.0f);
    Actor_MoveWithoutGravity(&self->actor);
    if (self->unk_366 == 2) {
        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_StartWithPlayerCs(self->csId, &self->actor);
            self->unk_366 = 3;
        } else {
            CutsceneManager_Queue(self->csId, 1);
            return;
        }
    } else if ((self->unk_366 == 1) && (self->unk_368 == 28)) {
        CutsceneManager_Stop(self->csId);
        self->csId = CutsceneManager_GetAdditionalCsId(self->csId);
        CutsceneManager_Queue(self->csId, 1);
        self->unk_366 = 2;
    }

    self->unk_368++;
}

#ifdef NON_MATCHING
// 2 words off, same size: the text-id lookup reloads unk_33A, where the game zero-extends the register it just stored.
void func_80ADC6D0(EnSellnuts* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        FUN_001d17fc(MessageMgr_Get()->window, 1);
        if (player->transformation == PLAYER_FORM_DEKU) {
            if (gCommonData.save.day == 3) {
                self->unk_33A = 2;
            } else {
                self->unk_33A = 1;
            }
        } else {
            self->unk_33A = 0;
        }
        self->unk_340 = sEnSellnutsTextIds[self->unk_33A];
        self->actionFunc = func_80ADB544;
    }
}
#endif

void FUN_00431f90(Actor* thisx, PlayState* play) {
    EnSellnuts* self = (EnSellnuts*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
