/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Nozoki/z_obj_nozoki.c:
 * func_80BA2790, func_80BA27C4 and func_80BA28DC, apart from z_obj_nozoki.cpp because MM3D's func_80BA2AB4 calls
 * func_80BA2790 out of line while func_80BA27C4 inlines it. `this` is `self` in C++ as in zeldaret/oot3d.
 * ObjNozoki_SetupAction, func_80BA26A8 and func_80BA2708 are static: MM3D inlines them. func_80BA26A8 takes play
 * and, before it starts or queues the cutscene, returns false while gCommonData's health is 0 or the player has
 * PLAYER_STATE1_DEAD; it tests csId < 0 (mm: <= CS_ID_NONE). MM3D reads mm's file-level D_80BA36B0 and D_80BA36B4
 * from PlayState (unk_CE24 and unk_CE28). func_80BA27C4's timers are 38 and 75 (mm's 25 and 50).
 * func_80BA28DC (under NON_MATCHING) plays NA_BGM_ENEMY through FUN_0015d050 where mm issues SEQCMD_PLAY_SEQUENCE,
 * and as the wall starts to close keeps world.pos.y in wallPosY and puts world.pos.y at home.pos.y.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Obj_Nozoki/z_obj_nozoki.h"

extern "C" {

static void ObjNozoki_SetupAction(ObjNozoki* self, ObjNozokiActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

static s32 func_80BA26A8(ObjNozoki* self, PlayState* play) {
    if (self->csId < 0) {
        return true;
    }

    Player* player = GET_PLAYER(play);

    if ((gCommonData.save.health == 0) || (player->stateFlags1 & PLAYER_STATE1_DEAD)) {
        return false;
    }

    if (CutsceneManager_IsNext(self->csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->csId, &self->dyna.actor);
        return true;
    }

    CutsceneManager_Queue(self->csId, 1);
    return false;
}

static s32 func_80BA2708(ObjNozoki* self, PlayState* play) {
    Actor* enemy = GET_FIRST_ENEMY(play);
    Vec3f sp30;

    while (enemy != NULL) {
        Actor_WorldToActorCoords(&self->dyna.actor, &sp30, &enemy->world.pos);
        if (sp30.z >= 0.0f) {
            return false;
        }
        enemy = enemy->next;
    }

    return true;
}

void func_80BA2790(ObjNozoki* self) {
    ObjNozoki_SetupAction(self, func_80BA28DC);
    self->dyna.actor.velocity.y = 0.0f;
    self->unk_15E = 0;
}

void func_80BA27C4(ObjNozoki* self, PlayState* play) {
    if (!(play->actorCtx.flags & ACTORCTX_FLAG_5)) {
        if (OBJNOZOKI_GET_200(&self->dyna.actor)) {
            if (!func_80BA2708(self, play)) {
                return;
            }
        } else {
            if (play->unk_CE24 != 0) {
                play->actorCtx.flags |= ACTORCTX_FLAG_7;
            }

            if (!Flags_GetSwitch(play, OBJNOZOKI_GET_SWITCH_FLAG1(&self->dyna.actor))) {
                return;
            }
        }

        if ((play->unk_CE24 == 0) || func_80BA26A8(self, play)) {
            func_80BA2790(self);
            if (play->unk_CE24 == 0) {
                self->unk_15E = 38;
                Audio_PlaySfx(NA_SE_SY_SECOM_WARNING);
            } else {
                self->unk_15E = CutsceneManager_GetLength(self->csId);
                if (self->unk_15E < 0) {
                    self->unk_15E = 75;
                }
                play->actorCtx.flags |= ACTORCTX_FLAG_4;
            }
        }
        GET_PLAYER(play)->speedXZ = 0.0f;
    }
}

#ifdef NON_MATCHING
// 4 words off: the game loads home.pos.y before world.pos.y and stores world.pos.y before wallPosY.
void func_80BA28DC(ObjNozoki* self, PlayState* play) {
    if (self->unk_15E != 0) {
        if (DECR(self->unk_15E) == 0) {
            Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_SLIDE_DOOR_OPEN);
        }
        return;
    }

    if (!(play->actorCtx.flags & ACTORCTX_FLAG_5)) {
        Math_StepToF(&self->dyna.actor.velocity.y, 15.0f, 3.0f);
        Math_StepToF(&self->dyna.actor.world.pos.y, self->dyna.actor.home.pos.y + 200.0f, self->dyna.actor.velocity.y);

        if (OBJNOZOKI_GET_200(&self->dyna.actor)) {
            if (!Flags_GetSwitch(play, OBJNOZOKI_GET_SWITCH_FLAG1(&self->dyna.actor))) {
                return;
            }
        } else if (Flags_GetSwitch(play, OBJNOZOKI_GET_SWITCH_FLAG1(&self->dyna.actor))) {
            s32 csId = self->dyna.actor.csId;

            if (csId == self->csId) {
                if (OBJNOZOKI_GET_400(&self->dyna.actor)) {
                    Vec3f sp28;

                    Actor_WorldToActorCoords(&self->dyna.actor, &sp28, &GET_PLAYER(play)->actor.world.pos);
                    if (sp28.z < -20.0f) {
                        self->csId = CutsceneManager_GetAdditionalCsId(self->csId);
                    }
                }
            } else if (play->unk_CE28 == 0) {
                if (func_80BA26A8(self, play)) {
                    play->unk_CE28 = 1;
                }
            } else if (CutsceneManager_GetCurrentCsId() != self->csId) {
                self->csId = csId;
                self->dyna.actor.params &= ~OBJNOZOKI_400;
                FUN_0015d050(NA_BGM_ENEMY);
            }
            return;
        }
    }

    ObjNozoki_SetupAction(self, func_80BA2AB4);
    CopyF32(&self->wallPosY, &self->dyna.actor.world.pos.y);
    CopyF32(&self->dyna.actor.world.pos.y, &self->dyna.actor.home.pos.y);
    self->dyna.actor.velocity.y = 0.0f;
    Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_SLIDE_DOOR_CLOSE);
}
#endif
}
