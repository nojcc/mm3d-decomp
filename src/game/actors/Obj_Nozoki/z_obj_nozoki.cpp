/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Nozoki/z_obj_nozoki.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D reads mm's file-level D_80BA36B8 from PlayState, and its timer of
 * 105 is mm's 70 scaled for 30 frames a second, as func_80BA3044's 30 is mm's 20 and func_80BA2BA4's 120 mm's 80;
 * func_80BA3044 also plays a sound once as the wall slides home. ObjNozoki_SetupAction is static: MM3D inlines it.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * ObjNozoki_Init (under NON_MATCHING) is mm's. func_80BA2790, func_80BA27C4 and func_80BA28DC are in
 * z_obj_nozoki_2.cpp: func_80BA2AB4 calls func_80BA2790 out of line, func_80BA27C4 inlines it.
 */
#include "game/actors/Obj_Nozoki/z_obj_nozoki.h"

extern "C" {

void func_80BA3044(ObjNozoki* self, PlayState* play) {
    Vec3f* target = &self->dyna.actor.focus.pos;
    s32 toHome = false;

    if (self->unk_15D == 0) {
        if (play->actorCtx.flags & ACTORCTX_FLAG_6) {
            self->unk_15D = 1;
            self->unk_15E = 30;
            Math_Vec3f_Copy(&self->dyna.actor.world.pos, target);
        } else if (!(play->actorCtx.flags & ACTORCTX_FLAG_5) &&
                   Flags_GetSwitch(play, OBJNOZOKI_GET_SWITCH_FLAG1(&self->dyna.actor))) {
            target = &self->dyna.actor.home.pos;
            toHome = true;
        }
    } else if (DECR(self->unk_15E) == 0) {
        target = &self->dyna.actor.home.pos;
        toHome = true;
    }

    Math_Vec3f_StepToXZ(&self->dyna.actor.world.pos, target, 8.0f);

    if (!toHome) {
        self->slideSfxPlayed = false;
    } else if (!self->slideSfxPlayed) {
        Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_IKANA_BLOCK_SWITCH);
        self->slideSfxPlayed = true;
    }
}

void func_80BA311C(ObjNozoki* self, PlayState* play) {
    if (self->unk_15D == 0) {
        if (Flags_GetSwitch(play, OBJNOZOKI_GET_SWITCH_FLAG1(&self->dyna.actor))) {
            self->unk_15D = 1;
            self->unk_15E = 105;
        }
    } else if (self->unk_15D == 1) {
        if (play->unk_CE2C > 40.0f) {
            self->unk_15D = 2;
            Actor_PlaySfx(&self->dyna.actor, NA_SE_PL_SIT_ON_HORSE);
        } else if (self->unk_15E != 0) {
            if (DECR(self->unk_15E) == 0) {
                Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_CONVEYOR_SHUTTER_OPEN);
            }
        } else {
            Math_StepToF(&self->dyna.actor.world.pos.y, self->dyna.actor.home.pos.y + 50.0f, 4.0f);
        }
    } else {
        Math_StepToF(&self->dyna.actor.world.pos.y, self->dyna.actor.home.pos.y, 4.0f);
    }
}

static void ObjNozoki_SetupAction(ObjNozoki* self, ObjNozokiActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

void func_80BA3230(ObjNozoki* self, PlayState* play) {
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_CAN_USE_CURIOSITY_SHOP_PEEPHOLE)) {
        Actor* npc = play->actorCtx.actorLists[ACTORCAT_NPC].head;
        Actor* test3 = SubS_FindActor(play, npc, ACTORCAT_NPC, ACTOR_EN_TEST3);

        if ((test3 != NULL) && (test3->draw != NULL)) {
            if ((play->curSpawn == 3) && !CHECK_WEEKEVENTREG(WEEKEVENTREG_64_40)) {
                self->dyna.actor.flags |=
                    (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY | ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED);
                self->dyna.actor.textId = 0x297A;
            } else {
                self->dyna.actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
                if (CHECK_WEEKEVENTREG(WEEKEVENTREG_64_40)) {
                    self->dyna.actor.textId = 0;
                } else {
                    self->dyna.actor.textId = 0x2979;
                }
            }

            if (Actor_TalkOfferAccepted(&self->dyna.actor, &play->state)) {
                ObjNozoki_SetupAction(self, func_80BA3344);
            } else {
                Actor_OfferTalk(&self->dyna.actor, play, 50.0f);
            }
        }
    }
}

void func_80BA2BA4(ObjNozoki* self, PlayState* play) {
    if (!Flags_GetSwitch(play, OBJNOZOKI_GET_SWITCH_FLAG1(&self->dyna.actor))) {
        self->dyna.actor.shape.rot.x = -0x1F40;
        self->unk_15E = 120;
    } else if (DECR(self->unk_15E) == 0) {
        ObjNozoki_SetupAction(self, func_80BA2C94);
    }
}

void func_80BA3344(ObjNozoki* self, PlayState* play) {
    if ((play->curSpawn == 3) && !CHECK_WEEKEVENTREG(WEEKEVENTREG_64_40)) {
        if (Actor_TextboxIsClosing(&self->dyna.actor, play)) {
            SET_WEEKEVENTREG(WEEKEVENTREG_64_40);
            self->dyna.actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
            ObjNozoki_SetupAction(self, func_80BA3230);
        }
    } else if ((self->dyna.actor.textId == 0) || Actor_TextboxIsClosing(&self->dyna.actor, play)) {
        play->nextEntrance = ENTRANCE(CURIOSITY_SHOP, 2);
        play->transitionTrigger = TRANS_TRIGGER_START;
    }
}

void func_80BA2AB4(ObjNozoki* self, PlayState* play) {
    self->dyna.actor.velocity.y = 30.0f;

    if (Math_StepToF(&self->wallPosY, self->dyna.actor.home.pos.y, 30.0f) && (play->unk_CE24 == 0)) {
        ObjNozoki_SetupAction(self, func_80BA27C4);
        play->unk_CE24 = 1;
    }

    if (!(play->actorCtx.flags & ACTORCTX_FLAG_5)) {
        if (!(OBJNOZOKI_GET_200(&self->dyna.actor)) &&
            Flags_GetSwitch(play, OBJNOZOKI_GET_SWITCH_FLAG1(&self->dyna.actor))) {
            CopyF32(&self->dyna.actor.world.pos.y, &self->wallPosY);
            func_80BA2790(self);
        }
    }
}

static InitChainEntry sInitChain[] = {
    ICHAIN_VEC3F(scale, 1, ICHAIN_CONTINUE),
    ICHAIN_U8(attentionRangeType, ATTENTION_RANGE_0, ICHAIN_STOP),
};

#ifdef NON_MATCHING
// 3 words off: in the SCENE_AYASHIISHOP branch the game loads func_80BA3230 into r0 and 4 into r1; armcc swaps them.
void ObjNozoki_Init(Actor* thisx, PlayState* play) {
    ObjNozoki* self = (ObjNozoki*)thisx;

    Actor_ProcessInitChain(&self->dyna.actor, sInitChain);
    self->dyna.actor.shape.rot.x = 0;
    self->dyna.actor.shape.rot.z = 0;
    self->csId = self->dyna.actor.csId;

    if (play->sceneNum == SCENE_AYASHIISHOP) {
        self->unk_15C = 4;
        ObjNozoki_SetupAction(self, func_80BA3230);
        self->dyna.actor.colChkInfo.cylRadius = -40;
    } else {
        self->unk_15C = OBJNOZOKI_GET_180(&self->dyna.actor);
        if (self->unk_15C == 0) {
            DynaPolyActor_Init(&self->dyna, 0);
        }
        ObjNozoki_SetupAction(self, func_80BA2514);
    }
}
#endif
}
