/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tru/z_en_tru.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_80A873B8
 * (static: MM3D inlines it) faces Link within 0x1700 (mm's 0x1600), and while Koume tries to get up she raises
 * her dust (func_80A86460) at frame 22 of that animation and lies back down at its end (mm raises the dust after
 * the change at its end). Animation_OnFrame is FUN_0022dc60 (MM3D's third argument, 2/3) and Rand_S16Offset is
 * FUN_001f7488.
 * func_80A881E0 raises Koume's dust (func_80A86460) only when EnTru_ChangeAnim changes the animation (mm raises it
 * unconditionally after the change).
 * The particle spawners run at 30 fps: func_80A85620 and func_80A85AA4 give each particle 3/2 of mm's frames
 * (rounded), and func_80A85E2C takes its count as a float. The unit's .data starts with the guards of the
 * function-local statics (func_80A85620's D_80A8B250, then func_80A86674's three, in reverse); the rest of it
 * (the message scripts, sAnimationInfo) is not ported yet. FUN_0053617c, an OverrideLimbDraw by its place in the unit,
 * only builds its static position and returns 0.
 * func_80A87880, giving Koume the red potion: MM3D does not set unk_34E's 0x10 when she takes it, sets Link's models
 * through FUN_0020a72c (mm's Player_SetModels), plays sound 0x1000760 at frame 13 of the take, and calls
 * func_80A85E2C out of line (MM3D inlines func_80A86674 into it).
 * func_80A87B48 (NON_MATCHING context, for its static's guard): the hover waits for the end of animation 12 within 20
 * frames, the white fade lasts 30 frames with its alpha scaled by 2/3, and Tatl's exchange item is cleared from
 * Link's byte at +0x11DCF.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6), and CopyVec3f
 * a whole vector.
 * EnTru_Destroy also frees three models at 0x157C (0x32AB44), of which it clears only the first, the skeleton
 * (0x32ABA0) and the face animations (0x32ABB0). */
#include "game/actors/En_Tru/z_en_tru.h"
#include "copy_vec3f.h"

extern "C" {

static void func_80A85620(EnTruUnkStruct* arg0, Vec3f* arg1, f32 arg2, f32 arg3, f32 arg4) {
    static Vec3fCtor D_80A8B250(0.0f, 0.02f, 0.0f);
    s16 i;

    for (i = 0; i < 30; i++, arg0++) {
        if (arg0->unk_00 == 0) {
            arg0->unk_02 = (s32)((Rand_ZeroFloat(20.0f) + arg4) * 3.0f / 2.0f + 0.5f);
            arg0->unk_01 = arg0->unk_02;
            arg0->unk_00 = 1;
            CopyF32(&arg0->unk_04.x, &arg1->x);
            CopyF32(&arg0->unk_04.y, &arg1->y);
            CopyF32(&arg0->unk_04.z, &arg1->z);
            CopyF32(&arg0->unk_1C.x, &gZeroVec3f.x);
            CopyF32(&arg0->unk_1C.y, &gZeroVec3f.y);
            CopyF32(&arg0->unk_1C.z, &gZeroVec3f.z);
            CopyF32(&arg0->unk_10.x, &D_80A8B250.x);
            CopyF32(&arg0->unk_10.y, &D_80A8B250.y);
            CopyF32(&arg0->unk_10.z, &D_80A8B250.z);
            arg0->unk_28 = arg2;
            arg0->unk_2C = arg3;
            break;
        }
    }
}

static void func_80A85AA4(EnTruUnkStruct* arg0, Vec3f* arg1, f32 arg2, f32 arg3, f32 arg4) {
    s16 i;

    for (i = 0; i < 30; i++, arg0++) {
        if (arg0->unk_00 == 0) {
            arg0->unk_02 = (s32)(arg4 * 3.0f / 2.0f + 0.5f);
            arg0->unk_01 = arg0->unk_02;
            arg0->unk_00 = 2;
            CopyF32(&arg0->unk_04.x, &arg1->x);
            CopyF32(&arg0->unk_04.y, &arg1->y);
            CopyF32(&arg0->unk_04.z, &arg1->z);
            CopyF32(&arg0->unk_1C.x, &gZeroVec3f.x);
            CopyF32(&arg0->unk_1C.y, &gZeroVec3f.y);
            CopyF32(&arg0->unk_1C.z, &gZeroVec3f.z);
            CopyF32(&arg0->unk_10.x, &gZeroVec3f.x);
            CopyF32(&arg0->unk_10.y, &gZeroVec3f.y);
            CopyF32(&arg0->unk_10.z, &gZeroVec3f.z);
            arg0->unk_28 = arg2;
            arg0->unk_2C = arg3;
            break;
        }
    }
}

void func_80A85E2C(EnTruUnkStruct* arg0, Vec3f* arg1, Vec3f* arg2, Vec3f* arg3, f32 arg4, f32 arg5, f32 arg6,
                   s32 arg7) {
    s32 i;

    for (i = 0; i < 30; i++, arg0++) {
        if (arg0->unk_00 == 0) {
            arg0->unk_02 = Rand_ZeroFloat(4.0f) + arg6;
            arg0->unk_01 = arg0->unk_02;
            arg0->unk_00 = arg7;
            CopyVec3f(&arg0->unk_04, arg1);
            CopyVec3f(&arg0->unk_1C, arg3);
            CopyVec3f(&arg0->unk_10, arg2);
            arg0->unk_28 = arg4;
            arg0->unk_2C = arg5;
            break;
        }
    }
}

#ifdef NON_MATCHING
// About 84 words off: the game inlines func_80A85E2C here, and armcc calls it now that its copies are CopyVec3f. With
// it inlined (three CopyF32 a copy) it was 66 off: register allocation (the game keeps 0x1FFE and the inlined
// func_80A85E2C's constants in other registers, and computes Rand_ZeroOne() * 4.0f + 12.0f with the operands the other
// way round). The game inlines func_80A85E2C here, so this needs func_80A85E2C in the file.
s32 func_80A86460(EnTru* self) {
    s32 i;
    Vec3f spB0;
    Vec3f spA4;
    Vec3f sp98;
    Vec3f sp8C;
    s16 phi_s1;

    Math_Vec3f_Copy(&spB0, &gZeroVec3f);
    Math_Vec3f_Copy(&sp8C, &gZeroVec3f);
    Math_Vec3f_Copy(&spA4, &gZeroVec3f);
    Math_Vec3f_Copy(&sp98, &gZeroVec3f);
    phi_s1 = (Rand_ZeroOne() * 360.0f) * 182.0f;
    spB0.z = 20.0f;
    Lib_Vec3f_TranslateAndRotateY(&self->actor.world.pos, self->actor.world.rot.y, &spB0, &sp8C);

    for (i = 0; i < 8; i++, phi_s1 += 0x1FFE) {
        Math_Vec3f_Copy(&spB0, &gZeroVec3f);
        spB0.y = 1.0f;
        spB0.z = Rand_ZeroOne() + 3.0f;
        Lib_Vec3f_TranslateAndRotateY(&gZeroVec3f, phi_s1, &spB0, &sp98);
        Math_Vec3f_Copy(&spB0, &gZeroVec3f);
        spB0.z = (Rand_ZeroOne() * 4.0f) + 12.0f;
        Lib_Vec3f_TranslateAndRotateY(&sp8C, phi_s1, &spB0, &spA4);
        func_80A85E2C(self->unk_394, &spA4, &gZeroVec3f, &sp98, 0.4f, 0.06f, 12.0f, 4);
    }

    return false;
}
#endif

static s32 func_80A86674(EnTru* self) {
    static Vec3fCtor D_80A8B3D8(0.0f, 24.0f, 16.0f);
    static Vec3fCtor D_80A8B3E4(0.0f, -3.0f, 3.0f);
    static Vec3fCtor D_80A8B3F0(0.0f, 0.5f, 0.0f);
    s32 pad;
    Vec3f sp40;
    Vec3f sp34;

    Lib_Vec3f_TranslateAndRotateY(&self->actor.world.pos, self->actor.world.rot.y, &D_80A8B3D8, &sp40);
    Lib_Vec3f_TranslateAndRotateY(&gZeroVec3f, self->actor.world.rot.y, &D_80A8B3E4, &sp34);
    if (self->unk_390 == 1) {
        func_80A85E2C(self->unk_394, &sp40, &D_80A8B3F0, &sp34, 0.2f, 0.1f, 12.0f, 3);
    } else if (self->unk_390 == 2) {
        func_80A85E2C(self->unk_394, &sp40, &D_80A8B3F0, &sp34, 0.2f, 0.1f, 12.0f, 5);
    }

    return false;
}

static s32 func_80A873B8(EnTru* self) {
    s16 yDiff = self->actor.yawTowardsPlayer - self->actor.world.rot.y;
    s32 ret;

    if ((u16)ABS_ALT(yDiff) < 0x1700) {
        ret = true;
    } else {
        ret = false;
    }
    return ret;
}

#ifdef NON_MATCHING
// 86 words off: the game keeps &self->skelAnime + 0x3C in r7 to read endFrame from (armcc reads it off self), which
// moves play, player and ret up a register; with func_80A85E2C in the file armcc also inlines it here, where the
// game calls it.
s32 func_80A87880(Actor* thisx, PlayState* play) {
    Player* player = GET_PLAYER(play);
    EnTru* self = (EnTru*)thisx;
    s32 ret = false;

    switch (self->unk_364) {
        case 0:
            CutsceneManager_Stop(self->csId);
            self->csId = CutsceneManager_GetAdditionalCsId(self->csId);
            self->unk_364++;
            FALLTHROUGH;
        case 1:
            if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
                CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
                CutsceneManager_Queue(self->csId, 1);
            } else if (CutsceneManager_IsNext(self->csId, 0)) {
                CutsceneManager_StartWithPlayerCs(self->csId, &self->actor);
                self->unk_364++;
            } else {
                CutsceneManager_Queue(self->csId, 1);
            }
            break;

        case 2:
            self->unk_34E &= ~0x8;
            self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
            self->actor.world.rot.y = self->actor.yawTowardsPlayer;
            EnTru_ChangeAnim(self, KOUME_ANIM_TAKE);
            self->unk_364++;
            break;

        case 3:
            if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
                self->unk_364++;
                EnTru_ChangeAnim(self, KOUME_ANIM_DRINK);
                self->actor.world.rot.y += 0x4000;
            } else if (FUN_0022dc60(&self->skelAnime, 12.0f, 2.0f / 3) && !(self->unk_34E & 0x800)) {
                self->unk_34E |= 0x400;
                self->unk_34E |= 0x800;
                FUN_0020a72c(player, PLAYER_MODELGROUP_DEFAULT);
            }
            if (FUN_0022dc60(&self->skelAnime, 13.0f, 2.0f / 3)) {
                Actor_PlaySfx(&self->actor, 0x1000760); // MM3D's, not in mm
            }
            break;

        case 4:
            if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
                self->unk_364++;
                EnTru_ChangeAnim(self, KOUME_ANIM_FINISHED_DRINKING);
                ret = true;
            } else if (FUN_0022dc60(&self->skelAnime, 28.0f, 2.0f / 3) ||
                       FUN_0022dc60(&self->skelAnime, 54.0f, 2.0f / 3) ||
                       FUN_0022dc60(&self->skelAnime, 82.0f, 2.0f / 3)) {
                if (FUN_0022dc60(&self->skelAnime, 82.0f, 2.0f / 3)) {
                    self->unk_34E &= ~0x400;
                    Player_UpdateBottleHeld(play, player, ITEM_BOTTLE, PLAYER_IA_BOTTLE_EMPTY);
                }
                Actor_PlaySfx(&self->actor, NA_SE_EN_KOUME_DRINK);
            } else if (FUN_0022dc60(&self->skelAnime, 140.0f, 2.0f / 3)) {
                Actor_PlaySfx(&self->actor, NA_SE_EN_KOUME_REGAIN);
            }

            if ((self->skelAnime.unk_3C.curFrame > 140.0f) && (self->skelAnime.unk_3C.curFrame < 145.0f)) {
                func_80A86674(self);
            }
            break;
    }

    if (ret == true) {
        self->msgScriptCallback = func_80A87B48;
        self->unk_364 = 0;
    }

    return ret;
}
#endif

#ifdef NON_MATCHING
// Not compared: context for the guard of func_80A85620's static at the start of the unit's .data.
s32 func_80A87B48(Actor* thisx, PlayState* play) {
    EnTru* self = (EnTru*)thisx;
    Player* player = GET_PLAYER(play);
    Vec3f sp4C;
    Vec3f sp40;
    s16 sp3E;
    s32 ret = false;

    switch (self->unk_364) {
        case 0:
            EnTru_ChangeAnim(self, KOUME_ANIM_HEALED);
            self->unk_364++;
            break;

        case 1:
            if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
                sp3E = BINANG_ROT180(Camera_GetCamDirYaw(GET_ACTIVE_CAM(play)));
                sp4C.z = 40.0f;
                Lib_Vec3f_TranslateAndRotateY(&self->actor.world.pos, sp3E, &sp4C, &sp40);
                func_80A85620(self->unk_394, &sp40, 2.0f, 0.08f, 60.0f);
                EnTru_ChangeAnim(self, KOUME_ANIM_HOVER1);
                Play_FillScreen(play, true, 160, 160, 160, 0);
                self->unk_370 = 30;
                self->unk_372 = 10;
                self->unk_364++;
            } else if (FUN_0022dc60(&self->skelAnime, 22.0f, 2.0f / 3)) {
                Actor_PlaySfx(&self->actor, NA_SE_EN_KOUME_MAGIC);
                func_80A85AA4(self->unk_394, &self->unk_1F8, 1.0f, 0.1f, 40.0f);
            }
            break;

        case 2:
            if ((self->animIndex == KOUME_ANIM_HOVER1) &&
                (fabsf(self->skelAnime.unk_3C.endFrame - self->skelAnime.unk_3C.curFrame) > 20.0f)) {
                break;
            }
            if (DECR(self->unk_370) != 0) {
                R_PLAY_FILL_SCREEN_ALPHA = 255.0f - (((fabsf(15 - self->unk_370) * 2.0f / 3.0f) / 10) * 255.0f);
                if (self->unk_370 == 14) {
                    self->actor.shape.shadowDraw = NULL;
                    self->unk_34E |= (0x200 | 0x8);
                    self->unk_34E &= ~0x800;
                    if (player->exchangeItemAction != PLAYER_IA_NONE) {
                        player->exchangeItemAction = PLAYER_IA_NONE;
                    }
                    EnTru_ChangeAnim(self, KOUME_ANIM_TAKE_OFF);
                }
            } else {
                Math_Vec3f_Copy(&sp4C, &gZeroVec3f);
                sp4C.z = 40.0f;
                Lib_Vec3f_TranslateAndRotateY(&self->actor.world.pos, sp3E, &sp4C, &sp40);
                R_PLAY_FILL_SCREEN_ON = false;
                self->unk_34E |= 0x8;
                ret = true;
            }
            break;
    }

    if (ret == true) {
        self->msgScriptCallback = func_80A87DC0;
        self->unk_364 = 0;
    }

    return ret;
}
#endif

void func_80A87FD0(EnTru* self, PlayState* play) {
    if (self->actor.draw != NULL) {
        if ((self->unk_34E & 0x80) || CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_KOUME_INJURED)) {
            if (func_80A873B8(self)) {
                SubS_SetOfferMode(&self->unk_34E, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
            } else {
                SubS_SetOfferMode(&self->unk_34E, SUBS_OFFER_MODE_NONE, SUBS_OFFER_MODE_MASK);
            }
        } else if (self->unk_34E & 0x40) {
            if (func_80A873B8(self)) {
                SubS_SetOfferMode(&self->unk_34E, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
            } else {
                SubS_SetOfferMode(&self->unk_34E, SUBS_OFFER_MODE_NONE, SUBS_OFFER_MODE_MASK);
            }

            if (self->animIndex == KOUME_ANIM_TRY_GET_UP) {
                if (FUN_0022dc60(&self->skelAnime, 22.0f, 2.0f / 3)) {
                    func_80A86460(self);
                } else if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
                    self->unk_362 = FUN_001f7488(40, 20);
                    EnTru_ChangeAnim(self, KOUME_ANIM_INJURED_LYING_DOWN_MORPH);
                }
            } else if (DECR(self->unk_362) == 0) {
                EnTru_ChangeAnim(self, KOUME_ANIM_TRY_GET_UP);
            }
        } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_KOUME_INJURED) &&
                   (fabsf(self->actor.playerHeightRel) < 10.0f) && (self->actor.xzDistToPlayer < 140.0f)) {
            SubS_SetOfferMode(&self->unk_34E, SUBS_OFFER_MODE_AUTO, SUBS_OFFER_MODE_MASK);
            self->unk_34E |= 0x1040;
            self->unk_362 = FUN_001f7488(40, 20);
        } else if (func_80A873B8(self)) {
            SubS_SetOfferMode(&self->unk_34E, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
        } else {
            SubS_SetOfferMode(&self->unk_34E, SUBS_OFFER_MODE_NONE, SUBS_OFFER_MODE_MASK);
        }
    }
}

void func_80A881E0(EnTru* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (MsgEvent_RunScript(&self->actor, play, self->msgScript, self->msgScriptCallback, &self->msgScriptPos)) {
        if (player->transformation != PLAYER_FORM_HUMAN) {
            self->unk_34E |= 0x80;
        }

        if (CutsceneManager_GetCurrentCsId() != CS_ID_NONE) {
            CutsceneManager_Stop(CutsceneManager_GetCurrentCsId());
        }

        if (!(self->unk_34E & 0x40) && !CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_KOUME_INJURED)) {
            EnTru_ChangeAnim(self, KOUME_ANIM_INJURED_LYING_DOWN);
        } else if (self->unk_34E & 0x80) {
            if (EnTru_ChangeAnim(self, KOUME_ANIM_INJURED_LYING_DOWN)) {
                func_80A86460(self);
            }
        } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_KOUME_INJURED)) {
            EnTru_ChangeAnim(self, KOUME_ANIM_INJURED_HEAD_UP_MORPH);
        }

        SubS_SetOfferMode(&self->unk_34E, SUBS_OFFER_MODE_NONE, SUBS_OFFER_MODE_MASK);
        self->unk_34E &= ~(0x1000 | 0x8);
        self->unk_34E |= 0x10;
        self->actor.shape.rot.y = self->actor.world.rot.y;
        self->actor.flags &= ~ACTOR_FLAG_TALK;
        self->msgScriptPos = 0;
        self->actionFunc = func_80A87FD0;
    }
}

s32 FUN_0053617c(void) {
    static Vec3fCtor sPos(3000.0f, -800.0f, 0.0f);

    return 0;
}

void EnTru_Destroy(Actor* thisx, PlayState* play) {
    EnTru* self = (EnTru*)thisx;

    Collider_DestroySphere(play, &self->collider);
    if (self->unk_157C != NULL) {
        FUN_0020b8b8(FUN_001f1398(), self->unk_157C);
        self->unk_157C = NULL;
    }
    if (self->unk_1580 != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), self->unk_1580);
    }
    if (self->unk_1584 != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), self->unk_1584);
    }
    FUN_001fd148(&self->skelAnime);
    FUN_001fdb54(&self->faceAnims);
}
}
