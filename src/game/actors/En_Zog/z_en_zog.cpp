/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zog/z_en_zog.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and these MM3D differences:
 * - func_80B93BE0 reads the next path point as points[1], where mm increments points, and tests
 *   path->count <= unk_2EC + 1, where mm tests unk_2EC + 1 >= path->count; func_80B93468 is static (MM3D inlines it);
 * - func_80B94470 tests the text id with a switch, where mm compares it; mm's play->msgCtx.currentTextId is
 *   Message_GetCurrentTextId() (include/z3Dmessage.h), here and in func_80B94D0C;
 * - func_80B93310 measures the shadow from unk_C94, a Vec3f mm does not have, where mm uses actor.focus.pos, and
 *   tests floorHeight > the saved y, where mm tests the saved y < floorHeight;
 * - func_80B94D0C sets unk_320 to 8 (mm's 5, scaled by 3 / 2);
 * - func_80B94A00, at the path's end, first puts the Zora at (-376, 80, 4793) facing 0xCA77 (its model 0x3BF4),
 *   sets the active camera's eye to (-426, 98, 4746) and at to (-356, 110, 4793), starts animation 6 (unk_302 1,
 *   unk_2FC and unk_2FE 2) and clears unk_CA0; its Animation_OnFrame tests are FUN_004cfac0 with MM3D's third
 *   argument, 2.0f / 3, and its last sound is one Actor_PlaySfx call with the id chosen by depthInWater.
 * - func_80B9451C sets MM3D's unk_CE8 when the Song of Healing is played in a form other than Link's, and the
 *   inlined func_80B943EC plays NA_SE_SY_TRE_BOX_APPEAR with Audio_PlaySfx where mm calls Actor_PlaySfx;
 *   func_80B93BA8 and func_80B943EC are static (MM3D inlines them).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * func_80B93310, func_80B94D0C and func_80B94A00 do not match yet (NON_MATCHING).
 * func_80B946FC reads the choice and the text id through their getters, and where mm clears msgLength it calls
 *   FUN_00606b1c (0x25E7E0 onwards); the next action is FUN_00382330.
 * func_80B948A8 sets unk_CE8 as func_80B9451C does (0x2ACF9C), and stores its four animation states in the order
 *   unk_300, unk_302, unk_2FE, unk_2FC (0x2AD014 to 0x2AD024), as two chained assignments; mm sets unk_300 and unk_2FE
 *   first and copies them. */
#include "game/actors/En_Zog/z_en_zog.h"

extern "C" {

static void func_80B93468(EnZog* self, PlayState* play) {
    Vec3s* points;

    self->path = &play->setupPathList[ENZOG_GET_PATH_INDEX(&self->actor)];
    if (self->path != NULL) {
        points = &((Vec3s*)Lib_SegmentedToVirtual(self->path->points))[self->unk_2EC];
        points++;

        self->actor.world.pos.x = points[-1].x;
        self->actor.world.pos.z = points[-1].z;
        self->actor.world.rot.y = Math_Atan2S(points->x - self->actor.world.pos.x, points->z - self->actor.world.pos.z);
        self->actor.speed = 0.0f;
    }
}

s32 func_80B93BE0(EnZog* self, PlayState* play) {
    Path* path = self->path;
    s16 temp_v0;
    Vec3s* points;

    if (self->path == NULL) {
        return false;
    }

    points = &((Vec3s*)Lib_SegmentedToVirtual(path->points))[self->unk_2EC];

    if (self->unk_30A & 1) {
        self->actor.world.pos.x = points->x;
        self->actor.world.pos.z = points->z;
        return true;
    }

    temp_v0 = Math_Atan2S(points[1].x - self->actor.world.pos.x, points[1].z - self->actor.world.pos.z);

    if (ABS_ALT(temp_v0 - self->actor.world.rot.y) > 0x4000) {
        self->unk_2EC++;
        func_80B93468(self, play);
        if (self->path->count <= (self->unk_2EC + 1)) {
            self->unk_30A |= 1;
            return true;
        }
    } else {
        self->actor.world.rot.y = temp_v0;
    }

    return false;
}

void func_80B94470(EnZog* self, PlayState* play) {
    if (Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) {
        if (Message_ShouldAdvance(play)) {
            switch (Message_GetCurrentTextId()) {
                case 0x103C:
                    Message_CloseTextbox(play);
                    self->actionFunc = func_80B9451C;
                    self->unk_300 = self->unk_302 = 0;
                    self->unk_31C = 2;
                    self->unk_31E = 0;
                    break;
            }
        }
    }
    func_80B93A48(self, play);
}

static void func_80B93B44(EnZog* self) {
    if (!(self->unk_30A & 4)) {
        if (self->csIdIndex != -1) {
            CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
        }
    }
    self->csIdIndex = -1;
    self->unk_30A &= ~4;
}

static void func_80B93BA8(EnZog* self, s16 csIdIndex) {
    func_80B93B44(self);
    self->csIdIndex = csIdIndex;
    self->unk_30A |= 4;
}

static void func_80B943EC(EnZog* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->unk_30A & 0x10) {
        if (!(player->stateFlags2 & PLAYER_STATE2_USING_OCARINA)) {
            self->unk_30A &= ~0x10;
        }
    } else if ((player->stateFlags2 & PLAYER_STATE2_USING_OCARINA) && (self->actor.xzDistToPlayer < 120.0f)) {
        self->unk_30A |= 0x10;
        Audio_PlaySfx(NA_SE_SY_TRE_BOX_APPEAR);
    }
}

void func_80B9451C(EnZog* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->unk_300 = 2;
        self->actionFunc = func_80B94470;
    } else if ((play->msgCtx.ocarinaMode == OCARINA_MODE_EVENT) && (self->actor.xzDistToPlayer < 120.0f)) {
        if (play->msgCtx.lastPlayedSong == OCARINA_SONG_HEALING) {
            if (GET_PLAYER_FORM == PLAYER_FORM_HUMAN) {
                func_80B93BA8(self, 2);
                self->actionFunc = func_80B943C0;
                self->actor.shape.shadowDraw = NULL;
            } else {
                self->unk_CE8 = true;
            }
        }
    } else if (self->actor.xzDistToPlayer < 120.0f) {
        Actor_OfferTalk(&self->actor, play, 150.0f);
    }
    func_80B943EC(self, play);
}

#ifdef NON_MATCHING
// 9 off: the game stores shadowAlpha with two conditional STRBs; armcc selects the value and stores it once.
void func_80B93310(Actor* thisx, Lights* mapper, PlayState* play) {
    Vec3f sp34;
    EnZog* self = (EnZog*)thisx;
    f32 sp2C;

    if (self->unk_322 > 0) {
        if (self->unk_30A & 8) {
            self->actor.shape.shadowAlpha = self->unk_322;
        } else {
            self->actor.shape.shadowAlpha = 255;
        }

        Math_Vec3f_Copy(&sp34, &self->actor.world.pos);

        sp2C = sqrtf(SQ(self->unk_C94.x - self->unk_2F0.x) + SQ(self->unk_C94.z - self->unk_2F0.z));
        if (sp2C < 12.0f) {
            sp2C = 12.0f;
        } else if (sp2C > 60.0f) {
            sp2C = 60.0f;
        }

        Math_Vec3f_Copy(&self->actor.world.pos, &self->unk_2F0);
        func_800B4AEC(play, &self->actor, 50.0f);
        if (self->actor.floorHeight > sp34.y) {
            self->actor.world.pos.y = self->actor.floorHeight;
        } else {
            self->actor.world.pos.y = sp34.y;
        }
        self->actor.scale.z *= sp2C * (1 / 12.0f);
        ActorShadow_DrawCircle(&self->actor, mapper, play);
        CopyF32(&self->actor.scale.z, &self->actor.scale.x);
        Math_Vec3f_Copy(&self->actor.world.pos, &sp34);
    }
}

static void func_80B93D2C(EnZog* self, PlayState* play) {
    s32 pad;
    Vec3f sp28;

    CopyF32(&sp28.x, &self->actor.world.pos.x);
    sp28.y = self->actor.world.pos.y;
    CopyF32(&sp28.z, &self->actor.world.pos.z);

    sp28.y += self->actor.depthInWater;
    self->actor.world.pos.y += (self->actor.depthInWater - 10.0f) + (2.0f * Math_SinS(self->unk_308));
    self->unk_308 += 0x200;
    if ((play->gameplayFrames % 16) == 0) {
        EffectSsGRipple_Spawn(play, &sp28, 150, 500, 0);
    }
}

// 4 off: in the inlined func_80B93D2C, armcc puts 2.0f and world.pos.y in each other's VFP registers.
void func_80B94D0C(EnZog* self, PlayState* play) {
    func_80B93D2C(self, play);
    self->actor.speed = 0.0f;
    if (self->unk_320 > 0) {
        self->unk_320--;
        self->unk_31C = 1;
        self->unk_31E = 1;
    } else {
        self->unk_31C = 2;
        self->unk_31E = 0;
    }

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        self->unk_320 = 8;
        switch (Message_GetCurrentTextId()) {
            case 0x1004:
            case 0x1005:
            case 0x1006:
                Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                break;

            case 0x1007:
                Message_CloseTextbox(play);
                self->actionFunc = func_80B94E34;
                self->unk_300 = 5;
                self->unk_320 = 0;
                self->unk_31C = 2;
                self->unk_31E = 0;
                func_80B93B44(self);
                break;
        }
    }
    func_80B93A48(self, play);
}

// 12 off: armcc swaps r0 and r1 around the week event flag test and moves `mov r0, r4` for func_80B93A48 after
// the yOffset test, where the game sets it up before.
void func_80B94A00(EnZog* self, PlayState* play) {
    s32 pad;
    Vec3f sp30;

    if (func_80B93BE0(self, play)) {
        Camera* camera;

        self->actor.world.pos.x = -376.0f;
        self->actor.world.pos.y = 80.0f;
        self->actor.world.pos.z = 4793.0f;
        self->actor.world.rot.x = 0;
        self->actor.world.rot.y = 0xCA77;
        self->actor.world.rot.z = 0;
        self->actor.shape.rot.x = 0;
        self->actor.shape.rot.y = 0x3BF4;
        self->actor.shape.rot.z = 0;
        camera = GET_ACTIVE_CAM(play);
        camera->eye.x = -426.0f;
        camera->eye.y = 98.0f;
        camera->eye.z = 4746.0f;
        camera->at.x = -356.0f;
        camera->at.y = 110.0f;
        camera->at.z = 4793.0f;
        self->unk_302 = 1;
        self->unk_2FC = 2;
        self->unk_2FE = 2;
        self->animIndex = ENZOG_ANIM_6;
        FUN_0050f550(&self->skelAnime, ENZOG_ANIM_6_INDEX);
        FUN_004cfab0(&self->skelAnime);
        self->unk_CA0 = 0;

        self->actionFunc = func_80B948A8;
        self->actor.flags |= ACTOR_FLAG_UPDATE_DURING_OCARINA;
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_29_20)) {
            self->actor.textId = 0x1009;
        } else {
            self->actor.textId = 0x1008;
            SET_WEEKEVENTREG(WEEKEVENTREG_29_20);
        }
        self->unk_300 = 2;
        self->unk_31C = 2;
        self->unk_31E = 0;
        return;
    }

    if ((self->skelAnime.unk_3C.curFrame >= 35.0f) ||
        ((self->skelAnime.unk_3C.curFrame >= 10.0f) && (self->skelAnime.unk_3C.curFrame <= 24.0f))) {
        self->actor.speed = 0.0f;
    } else {
        self->actor.speed = 1.5f;
    }

    if ((self->actor.depthInWater > 0.0f) && ((play->gameplayFrames % 8) == 0)) {
        CopyF32(&sp30.x, &self->actor.world.pos.x);
        sp30.y = self->actor.world.pos.y;
        CopyF32(&sp30.z, &self->actor.world.pos.z);
        sp30.y += self->actor.depthInWater;
        EffectSsGRipple_Spawn(play, &sp30, 150, 500, 0);
    }

    if (self->actor.shape.yOffset > 0.0f) {
        self->actor.shape.yOffset -= 20.0f;
    }

    func_80B93A48(self, play);

    if ((self->animIndex == ENZOG_ANIM_4) &&
        (FUN_004cfac0(&self->skelAnime, 136.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 155.0f, 2.0f / 3))) {
        Actor_PlaySfx(&self->actor, NA_SE_PL_WALK_GROUND + SURFACE_SFX_OFFSET_WATER_SHALLOW);
    }

    if ((self->animIndex == ENZOG_ANIM_5) &&
        (FUN_004cfac0(&self->skelAnime, 12.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 37.0f, 2.0f / 3))) {
        Actor_PlaySfx(&self->actor, (self->actor.depthInWater > 0.0f)
                                        ? NA_SE_PL_WALK_GROUND + SURFACE_SFX_OFFSET_WATER_SHALLOW
                                        : NA_SE_PL_WALK_GROUND + SURFACE_SFX_OFFSET_SAND);
    }
}
#endif

void func_80B946FC(EnZog* self, PlayState* play) {
    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_CHOICE:
            if (Message_ShouldAdvance(play)) {
                switch (Message_GetChoiceIndex()) {
                    case 0:
                        Audio_PlaySfx_MessageDecide();
                        FUN_00606b1c(MessageMgr_Get()->window, 1);
                        self->actionFunc = FUN_00382330;
                        func_80B93BA8(self, 1);
                        break;

                    case 1:
                        Audio_PlaySfx_MessageCancel();
                        Message_ContinueTextbox(play, 0x1014);
                        break;
                }
            }
            break;

        case TEXT_STATE_EVENT:
            if (Message_ShouldAdvance(play)) {
                switch (Message_GetCurrentTextId()) {
                    case 0x1008:
                        Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                        break;

                    case 0x1009:
                        self->unk_300 = 4;
                        Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                        break;

                    case 0x1014:
                        Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                        break;

                    case 0x1015:
                        Message_CloseTextbox(play);
                        self->actionFunc = func_80B948A8;
                        self->unk_300 = self->unk_302 = 0;
                        self->unk_31C = 2;
                        self->unk_31E = 0;
                        return;
                }
            }
            break;
    }

    func_80B93A48(self, play);
}

void func_80B948A8(EnZog* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->unk_300 = 2;
        self->actionFunc = func_80B946FC;
    } else if ((play->msgCtx.ocarinaMode == OCARINA_MODE_EVENT) && (self->actor.xzDistToPlayer < 120.0f)) {
        if (play->msgCtx.lastPlayedSong == OCARINA_SONG_HEALING) {
            if (GET_PLAYER_FORM == PLAYER_FORM_HUMAN) {
                func_80B93BA8(self, 2);
                self->actionFunc = func_80B943C0;
                self->actor.shape.shadowDraw = NULL;
            } else {
                self->unk_CE8 = true;
            }
        }
        return;
    } else {
        if ((self->unk_302 == 2) && (self->unk_2FC == 2)) {
            self->unk_302 = self->unk_300 = 0;
            self->unk_2FC = self->unk_2FE = 3;
            func_80B93B44(self);
        }

        if ((self->unk_302 == 0) && (self->actor.xzDistToPlayer < 120.0f)) {
            Actor_OfferTalk(&self->actor, play, 150.0f);
        }
    }
    func_80B93A48(self, play);
    func_80B943EC(self, play);
}
}
