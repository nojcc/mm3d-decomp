/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ingate/z_bg_ingate.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, DynaPolyActor_IsPlayerOnTop as
 * FUN_004ec7dc, and a check MM3D adds that the player has health left before the boat's text.
 * func_80953F14's inlined func_80953B40 sets timePathTotalTime to 6000 and 3000 (mm's 4000 and 2000, 30 frames a
 * second) and timePathElapsedTime, a float in MM3D, to 0. func_809543D4 reads the choice through
 * Message_GetChoiceIndex; MM3D adds SET_EVENTINF(EVENTINF_25) after the 0x9E5 answer's decide sound, and takes
 * the 0x9E6 answer's yes only while the player has health left (the no branch otherwise). func_80954340 does not
 * call Environment_StopTime after func_80953F14 (mm does).
 * BgIngate_Init (NON_MATCHING), the init slot of the actor's profile (0x65DA24, actor 0x77): MM3D's mesh is
 * FUN_00334434(actor, play, 0) and it makes a model (func_003B9C2C(actor, play, 0, 1)); mm's Interface_InitMinigame
 * and func_80953F8C are FUN_0041a3e0 and FUN_0052dea0. Its play2 and play are mm's; play2 goes to every call that
 * takes play whole. BgIngate_FindActor is static because MM3D inlines it.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/Bg_Ingate/z_bg_ingate.h"

extern "C" {

void func_809541B8(BgIngate* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->unk160 & 0x4) {
        if ((player->transformation == PLAYER_FORM_HUMAN) && (player->actor.bgCheckFlags & BGCHECKFLAG_GROUND) &&
            (self->dyna.actor.xzDistToPlayer < 40.0f)) {
            if ((self->dyna.actor.playerHeightRel > 15.0f) && (gCommonData.save.health != 0)) {
                Player_SetCsActionWithHaltedActors(play, &self->dyna.actor, PLAYER_CSACTION_WAIT);
                self->dyna.actor.textId = 0x9E6;
                Message_StartTextbox(play, self->dyna.actor.textId, NULL);
                self->actionFunc = func_809543D4;
            }
        }
    } else if (!FUN_004ec7dc(&self->dyna)) {
        self->unk160 |= 4;
    }
}

static void func_80953B40(BgIngate* self) {
    s32 temp;

    if (!CHECK_EVENTINF(EVENTINF_35)) {
        self->timePathTotalTime = 4 * 1500;
        self->timePathTimeSpeed = 4;
    } else {
        self->timePathTotalTime = 1 * 3000;
        self->timePathTimeSpeed = 1;
    }
    temp = self->timePath->count - (SUBS_TIME_PATHING_ORDER - 1);
    self->timePathWaypointTime = self->timePathTotalTime / temp;
    self->timePathWaypoint = SUBS_TIME_PATHING_ORDER - 1;
    self->timePathElapsedTime = 0;
    self->unk160 &= ~0x1;
    self->unk160 &= ~0x2;
}

static s32 func_80953DA8(BgIngate* self, PlayState* play) {
    Camera* mainCam = Play_GetCamera(play, CAM_ID_MAIN);

    if (CHECK_EVENTINF(EVENTINF_35)) {
        Player_SetCsActionWithHaltedActors(play, &self->dyna.actor, PLAYER_CSACTION_WAIT);
    } else {
        SET_EVENTINF(EVENTINF_41);
    }
    Camera_ChangeSetting(mainCam, CAM_SET_BOAT_CRUISE);
    play->bButtonAmmoPlusOne = 99;

    return false;
}

void func_80953F14(BgIngate* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    player->actor.shape.rot.y = self->dyna.actor.shape.rot.y;
    player->actor.world.rot.y = player->actor.shape.rot.y;
    player->yaw = player->actor.shape.rot.y;
    player->actor.focus.rot.y = player->actor.shape.rot.y;
    self->unk160 |= 0x10;
    func_80953DA8(self, play);
    if (self->timePath != NULL) {
        func_80953B40(self);
    }
    self->csId = CS_ID_NONE;
    self->actionFunc = func_80953F9C;
}

void func_809543D4(BgIngate* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (((talkState == TEXT_STATE_CHOICE) || (talkState == TEXT_STATE_EVENT)) && Message_ShouldAdvance(play)) {
        switch (self->dyna.actor.textId) {
            case 0x9E4:
                self->dyna.actor.textId = 0x9E5;
                Message_ContinueTextbox(play, self->dyna.actor.textId);
                break;

            case 0x9E5:
                if (Message_GetChoiceIndex() == 0) {
                    Player_SetCsActionWithHaltedActors(play, &self->dyna.actor, PLAYER_CSACTION_END);
                    self->unk160 &= ~0x4;
                    self->actionFunc = func_809541B8;
                    Environment_StartTime();
                    Audio_PlaySfx_MessageDecide();
                    SET_EVENTINF(EVENTINF_25);
                } else {
                    if (self->timePath != NULL) {
                        self->timePath = &play->setupPathList[self->timePath->additionalPathIndex];
                    }
                    func_80953F14(self, play);
                    CLEAR_WEEKEVENTREG(WEEKEVENTREG_90_40);
                    Audio_PlaySfx_MessageCancel();
                }
                Message_CloseTextbox(play);
                break;

            case 0x9E6:
                if ((Message_GetChoiceIndex() == 0) && (gCommonData.save.health != 0)) {
                    func_80953EA4(self, play);
                    CLEAR_WEEKEVENTREG(WEEKEVENTREG_90_40);
                    Audio_PlaySfx_MessageDecide();
                } else {
                    Player_SetCsActionWithHaltedActors(play, &self->dyna.actor, PLAYER_CSACTION_END);
                    self->unk160 &= ~0x4;
                    self->actionFunc = func_809541B8;
                    Environment_StartTime();
                    Audio_PlaySfx_MessageCancel();
                }
                Message_CloseTextbox(play);
                break;
        }
    }
}

void func_80954340(BgIngate* self, PlayState* play) {
    if (DECR(self->unk16A) == 0) {
        if (self->timePath != NULL) {
            Player_SetCsActionWithHaltedActors(play, &self->dyna.actor, PLAYER_CSACTION_END);
            self->timePath = &play->setupPathList[self->timePath->additionalPathIndex];
            func_80953F14(self, play);
        }
    }
}

#ifdef NON_MATCHING
// 8 words off: the game keeps self + 0x200 in r6 and gCommonData in r7, this the other way round.
static Actor* BgIngate_FindActor(BgIngate* self, PlayState* play, u8 actorCategory, s16 actorId) {
    Actor* actorIter = NULL;

    while (true) {
        actorIter = SubS_FindActor(play, actorIter, actorCategory, actorId);

        if (actorIter == NULL) {
            break;
        }

        if ((actorIter != &self->dyna.actor) && (actorIter->update != NULL)) {
            break;
        }

        if (actorIter->next == NULL) {
            actorIter = NULL;
            break;
        }
        actorIter = actorIter->next;
    }

    return actorIter;
}

void BgIngate_Init(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    BgIngate* self = (BgIngate*)thisx;
    s32 phi_a2;
    Vec3s* sp38;
    Vec3f sp2C;
    Vec3f sp20;

    if (BgIngate_FindActor(self, play2, ACTORCAT_BG, ACTOR_BG_INGATE) == NULL) {
        DynaPolyActor_Init(&self->dyna, DYNA_TRANSFORM_POS | DYNA_TRANSFORM_ROT_Y);
        DynaPolyActor_LoadMesh(play2, &self->dyna, (CollisionHeader*)FUN_00334434(thisx, play2, 0));
        self->model = func_003B9C2C(thisx, play2, 0, 1);
        self->unk160 = 0;
        self->unk160 |= 0x8;
        self->unk160 |= 0x10;
        Actor_SetScale(thisx, 1.0f);
        self->timePath = SubS_GetAdditionalPath(play2, BGINGATE_GET_PATH_INDEX(thisx), 0);
        thisx->room = -1;
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_WOODFALL_TEMPLE)) {
            CLEAR_WEEKEVENTREG(WEEKEVENTREG_90_40);
        }
        if (!CHECK_EVENTINF(EVENTINF_35) && CHECK_WEEKEVENTREG(WEEKEVENTREG_90_40)) {
            phi_a2 = 1;
            self->unk16C = 1;
            self->actionFunc = func_809541B8;
        } else if (play->curSpawn == 6) {
            phi_a2 = 0;
            func_80953F14(self, play2);
            if (CHECK_EVENTINF(EVENTINF_35)) {
                FUN_0041a3e0(play2);
            } else {
                SET_EVENTINF(EVENTINF_41);
            }
        } else {
            phi_a2 = 0;
            self->actionFunc = (BgIngateActionFunc)FUN_0052dea0;
        }
        self->timePath = SubS_GetAdditionalPath(play2, BGINGATE_GET_PATH_INDEX(thisx), phi_a2);
        if (self->timePath != NULL) {
            sp38 = (Vec3s*)Lib_SegmentedToVirtual(self->timePath->points);
            Math_Vec3s_ToVec3f(&sp2C, &sp38[0]);
            Math_Vec3s_ToVec3f(&sp20, &sp38[1]);
            thisx->world.rot.y = Math_Vec3f_Yaw(&sp2C, &sp20);
            thisx->shape.rot.y = thisx->world.rot.y;
            CopyF32(&thisx->world.pos.x, &sp2C.x);
            thisx->world.pos.y = -15.0f;
            CopyF32(&thisx->world.pos.z, &sp2C.z);
        }
        self->timePath = SubS_GetAdditionalPath(play2, BGINGATE_GET_PATH_INDEX(thisx), 0);
    } else {
        Actor_Kill(thisx);
    }
}
#endif

// 0x41B280, mm's BgIngate_Draw by the draw slot of the actor's profile (0x65DA24): draws the model with a
// copy of the actor's matrix.
void FUN_0041b280(Actor* thisx, PlayState* play) {
    BgIngate* self = (BgIngate*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
