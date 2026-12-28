/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Ghaka/z_obj_ghaka.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and func_80B3C39C's yaw test,
 * the same range with the bounds 0x5555 and the strict compares (mm's <= -0x5556 and >= 0x5556 compile to two signed
 * compares where MM3D has one unsigned one); func_80B3C39C inlines func_80B3C29C and func_80B3C2B0, static here.
 * func_80B3C4E0 closes the message window with FUN_001d17fc where mm sets msgMode to closing and stateTimer to 4.
 * func_80B3C624 (NON_MATCHING) keeps Math_StepToS's result in an s8 (mm's u8), calls func_80B3C260 out of line and
 * inlines func_80B3C2C4 (static), whose spawns pass MM3D's extra argument 1 and its id for Bg_Goron_Oyu (0x18E).
 * FUN_003dbb24 (mm's ObjGhaka_Destroy) also frees MM3D's model (0x3DBB40). */
#include "game/actors/Obj_Ghaka/z_obj_ghaka.h"

extern "C" {

static void func_80B3C29C(ObjGhaka* self) {
    self->actionFunc = func_80B3C4E0;
}

static void func_80B3C2B0(ObjGhaka* self) {
    self->actionFunc = func_80B3C624;
}

void func_80B3C39C(ObjGhaka* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 yaw = self->dyna.actor.yawTowardsPlayer - self->dyna.actor.shape.rot.y;

    if (Actor_TalkOfferAccepted(&self->dyna.actor, &play->state)) {
        func_80B3C29C(self);
    } else if ((self->dyna.actor.xzDistToPlayer < 100.0f) || self->dyna.actor.isLockedOn) {
        if ((yaw < -0x5555) || (yaw > 0x5555)) {
            Actor_OfferTalkNearColChkInfoCylinder(&self->dyna.actor, play);
            if (player->transformation == PLAYER_FORM_GORON) {
                self->dyna.actor.textId = 0xCF3;
            } else {
                self->dyna.actor.textId = 0xCF2;
            }
        }
    }

    if ((self->dyna.pushForce < 0.0f) && !CHECK_WEEKEVENTREG(WEEKEVENTREG_20_20) &&
        (player->transformation == PLAYER_FORM_GORON)) {
        func_80B3C2B0(self);
    } else {
        player->stateFlags2 &= ~PLAYER_STATE2_10;
        self->dyna.pushForce = 0.0f;
    }
}

void func_80B3C4E0(ObjGhaka* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (talkState == TEXT_STATE_EVENT) {
        if (Message_ShouldAdvance(play)) {
            FUN_001d17fc(MessageMgr_Get()->window, 1);
            func_80B3C260(self);
        }
    } else if (talkState == TEXT_STATE_CHOICE) {
        if (Message_ShouldAdvance(play)) {
            switch (Message_GetChoiceIndex()) {
                case 0:
                    Audio_PlaySfx_MessageDecide();
                    self->dyna.actor.textId = 0xCF5;
                    Message_StartTextbox(play, self->dyna.actor.textId, &self->dyna.actor);
                    break;

                case 1:
                    Audio_PlaySfx_MessageDecide();
                    self->dyna.actor.textId = 0xCF7;
                    Message_StartTextbox(play, self->dyna.actor.textId, &self->dyna.actor);
                    break;

                case 2:
                    Audio_PlaySfx_MessageCancel();
                    FUN_001d17fc(MessageMgr_Get()->window, 1);
                    func_80B3C260(self);
                    break;
            }
        }
    }
}

#ifdef NON_MATCHING
// 25 words off: the game reads halfDaysBits in each branch of the inlined func_80B3C2C4 (armcc reads it once before
// the test) and schedules the spawn's arguments around it.
static void func_80B3C2C4(ObjGhaka* self, PlayState* play) {
    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_20_20)) {
        Actor_SpawnAsChildAndCutscene(&play->actorCtx, play, ACTOR_BG_GORON_OYU, 0.0f, 25.0f, 261.0f, 0, 0, 0, 0,
                                      self->dyna.actor.csId, self->dyna.actor.halfDaysBits, NULL, 1);
    } else {
        Actor_SpawnAsChildAndCutscene(&play->actorCtx, play, ACTOR_BG_GORON_OYU, 0.0f, 25.0f, 261.0f, 0, 0, 0, 1,
                                      CS_ID_NONE, self->dyna.actor.halfDaysBits, NULL, 1);
    }
}

void func_80B3C624(ObjGhaka* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s8 stepTemp = Math_StepToS(&self->unk_168, 0x64, 1);

    self->dyna.actor.world.pos.z = self->dyna.actor.home.pos.z + self->unk_168;

    if (stepTemp) {
        player->stateFlags2 &= ~PLAYER_STATE2_10;
        self->dyna.pushForce = 0.0f;
        func_80B3C2C4(self, play);
        SET_WEEKEVENTREG(WEEKEVENTREG_20_20);
        func_80B3C260(self);
        Audio_PlaySfx_AtPos(&D_80B3C960, NA_SE_EV_BLOCK_BOUND);
    } else {
        Audio_PlaySfx_AtPos(&D_80B3C960, NA_SE_EV_ROCK_SLIDE);
    }
}
#endif

void FUN_003dbb24(Actor* thisx, PlayState* play) {
    ObjGhaka* self = (ObjGhaka*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    FUN_004d196c(self, &self->model, NULL);
}
}
