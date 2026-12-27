/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Comb/z_obj_comb.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits:
 * ObjComb_Init makes the model with func_003B9C2C(actor, play, 1, 1) and sets bit 3 of the actor's unk_020[0] before
 * Collider_InitJntSph; func_8098CE40 reads the treasure flag from bits 2-7 of the Skulltula's params (mm's mask is
 * 0x3FC, MM3D's 0xFC); Actor_Spawn takes MM3D's extra argument (1); ObjComb_Update calls FUN_00512adc(play,
 * &collider.elements[0].base, 0) after clearing AC_HIT and tests csId >= 0 where mm tests > CS_ID_NONE; func_8098DE58's
 * timer is 150 (mm's 100, 30 frames a second), so unk_1B4 is a s16; CutsceneManager_Queue and CutsceneManager_IsNext
 * take MM3D's extra argument. func_8098CE40, func_8098D870, func_8098D99C, func_8098DC44 and func_8098DE58 are static
 * (MM3D inlines them); func_8098D8C8 stays out of line.
 */
#include "game/actors/Obj_Comb/z_obj_comb.h"

extern "C" {

static bool func_8098CE40(ObjComb* self, PlayState* play) {
    s32 phi_a2 = -1;
    s32 temp_v0 = (OBJCOMB_GET_1F(&self->actor) << 2) | 0xFF01;

    if ((u8)temp_v0 & 3) {
        phi_a2 = ((temp_v0 & 0xFC) >> 2) & 0xFF;
    }

    return ((phi_a2 < 0) == 1) || !Flags_GetTreasure(play, phi_a2);
}

static void func_8098D870(ObjComb* self, PlayState* play) {
    s32 temp_v0 = func_800A8150(OBJCOMB_GET_3F(&self->actor));

    if (temp_v0 >= 0) {
        Item_DropCollectible(play, &self->actor.world.pos, ((OBJCOMB_GET_7F00(&self->actor)) << 8) | temp_v0);
    }
}

static void func_8098D99C(ObjComb* self, PlayState* play) {
    s32 params;
    Actor* temp_v0;

    if (func_8098CE40(self, play)) {
        params = (OBJCOMB_GET_1F(&self->actor) << 2) | 0xFF01;
        temp_v0 = Actor_Spawn(&play->actorCtx, play, ACTOR_EN_SW, self->actor.world.pos.x, self->actor.world.pos.y,
                              self->actor.world.pos.z, 0, self->actor.home.rot.y, 0, params, 1);

        if (temp_v0 != NULL) {
            temp_v0->parent = &self->actor;
            if (self->actionFunc == func_8098DC60) {
                temp_v0->velocity.y = 8.0f;
                temp_v0->speed = 2.0f;
            } else {
                temp_v0->velocity.y = 10.0f;
                temp_v0->speed = 2.0f;
            }
            self->unk_1B6 = 1;
            Audio_PlaySfx(NA_SE_SY_TRE_BOX_APPEAR);
        }
    }
}

#ifdef NON_MATCHING
// 5 words off: the game loads params for the Skulltula's params into r2 and masks it into r0, where this loads and
// masks in r0 and builds the stack pointer in r2 first.
void func_8098DA74(ObjComb* self, PlayState* play) {
    s32 temp_v0 = OBJCOMB_GET_8000(&self->actor) | OBJCOMB_GET_80(&self->actor);

    if (temp_v0 == 0) {
        func_8098D870(self, play);
    } else if (temp_v0 == 1) {
        func_8098D8C8(self, play);
    } else {
        func_8098D99C(self, play);
    }
}
#endif

static void func_8098DC44(ObjComb* self) {
    self->unk_1AC = 0x2EE0;
    self->actionFunc = func_8098DC60;
}

#ifdef NON_MATCHING
// 4 words off. It matches with thisx and self mixed, which is steering (CONTRIBUTING section 6).
void ObjComb_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    ObjComb* self = (ObjComb*)thisx;
    s32 sp2C = OBJCOMB_GET_8000(&self->actor) | OBJCOMB_GET_80(&self->actor);

    Actor_ProcessInitChain(&self->actor, sObjCombInitChain);
    self->model = func_003B9C2C(&self->actor, play, 1, 1);
    self->actor.unk_020[0] |= 8;
    Collider_InitJntSph(play, &self->collider);

    if ((sp2C == 1) && OBJCOMB_GET_10(&self->actor) && CHECK_WEEKEVENTREG(WEEKEVENTREG_83_02)) {
        Actor_Kill(&self->actor);
        return;
    }

    Collider_SetJntSph(play, &self->collider, &self->actor, &sObjCombJntSphInit, self->colliderElements);

    if ((sp2C == 0) && Item_CanDropBigFairy(play, OBJCOMB_GET_3F(&self->actor), OBJCOMB_GET_7F00(&self->actor))) {
        self->unk_1B7 = 1;
        self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    }

    if ((sp2C != 2) || !func_8098CE40(self, play)) {
        self->unk_1B8 = -1;
    }
    func_8098DC44(self);
}
#endif

static void func_8098DE58(ObjComb* self) {
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->unk_1B4 = 150;
    self->actor.terminalVelocity = -20.0f;
    self->actor.gravity = -1.5f;
    self->actor.speed = 0.0f;
    self->actionFunc = func_8098DEA0;
}

#ifdef NON_MATCHING
// 32 words off: in the inlined func_8098DE58 the game copies self into r1 and then r0 and stores through r0 (a
// second register for an inlined helper), and clears AC_HIT through r1 where this uses r0.
void ObjComb_Update(Actor* thisx, PlayState* play) {
    ObjComb* self = (ObjComb*)thisx;

    self->unk_1B3 = (self->collider.base.acFlags & AC_HIT) != 0;
    if (self->unk_1B3) {
        self->collider.base.acFlags &= ~AC_HIT;
        FUN_00512adc(play, &self->collider.elements[0].base, 0);
    }

    if (self->unk_1B2 > 0) {
        self->unk_1B2--;
        if (self->unk_1B2 == 0) {
            func_8098DE58(self);
        }
    }

    self->actionFunc(self, play);

    if (self->actor.update == NULL) {
        if ((self->unk_1B5 == 2) && (CutsceneManager_GetCutsceneScriptIndex(self->actor.csId) == -1)) {
            CutsceneManager_Stop(self->actor.csId);
            self->unk_1B5 = 0;
        }
    } else {
        if (self->unk_1B5 != 0) {
            Actor_SetFocus(&self->actor, 0.0f);
            if (self->unk_1B5 == 1) {
                if (CutsceneManager_IsNext(self->actor.csId, 0)) {
                    CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
                    if (self->actor.csId >= 0) {
                        Player_SetCsActionWithHaltedActors(play, &self->actor, PLAYER_CSACTION_1);
                    }

                    if (((OBJCOMB_GET_8000(&self->actor) | OBJCOMB_GET_80(&self->actor)) == 1) &&
                        OBJCOMB_GET_10(&self->actor)) {
                        SET_WEEKEVENTREG(WEEKEVENTREG_83_02);
                    }

                    self->unk_1B5 = 2;
                } else {
                    CutsceneManager_Queue(self->actor.csId, 1);
                }
            }
        }

        if (self->unk_1B7 != 0) {
            play->actorCtx.flags |= ACTORCTX_FLAG_3;
            self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        }
    }
}
#endif
}
