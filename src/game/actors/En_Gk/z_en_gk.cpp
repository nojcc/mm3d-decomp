/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gk/z_en_gk.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * FUN_00322344 is mm's func_80B51698 without its test of the current frame against the last: it still asks for the
 * last frame (0x322368) and does not use it. FUN_00503698 stands in for Actor_ChangeAnimationByInfo.
 * FUN_005463b0 is mm's func_80B5202C, with func_80B50854 and func_80B51410 inlined. MM3D's: CutsceneManager_IsNext
 * takes 0 (0x546420) and CutsceneManager_Queue takes 1 (0x5464A4), and the cry is 0x1000552 at the actor's position
 * (0x5465C4 to 0x5465D0). */
#include "game/actors/En_Gk/z_en_gk.h"

extern "C" {

static s32 func_80B50854(EnGk* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (!(self->unk_4E4 & 0x40)) {
        if (player->stateFlags2 & PLAYER_STATE2_USING_OCARINA) {
            self->unk_4E4 |= 0x40;
            Audio_PlaySfx(NA_SE_SY_TRE_BOX_APPEAR);
        }
    } else if (!(player->stateFlags2 & PLAYER_STATE2_USING_OCARINA)) {
        self->unk_4E4 &= ~0x40;
    }

    if ((player->transformation == PLAYER_FORM_GORON) && (play->msgCtx.ocarinaMode == OCARINA_MODE_EVENT) &&
        (play->msgCtx.lastPlayedSong == OCARINA_SONG_GORON_LULLABY)) {
        Flags_SetSwitch(play, ENGK_GET_SWITCH_FLAG(&self->actor));
        self->animIndex = ENGK_ANIM_3;
        FUN_00503698(&self->skelAnime, D_0067746C, ENGK_ANIM_3);
        self->actionFunc = FUN_003222d0;
        return true;
    }
    return false;
}

static void func_80B51410(EnGk* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->actor.xzDistToPlayer < 100.0f) {
        if ((player->transformation == PLAYER_FORM_GORON) && (play->msgCtx.ocarinaMode == OCARINA_MODE_EVENT) &&
            (play->msgCtx.lastPlayedSong == OCARINA_SONG_GORON_LULLABY_INTRO)) {
            self->unk_4E4 |= 0x20;
        }

        if (CutsceneManager_IsNext(self->csId, 0)) {
            Actor_PlaySfx(&self->actor, 0x1000680);
            CutsceneManager_Start(self->csId, &self->actor);
            self->unk_4E4 &= ~0x20;
            return;
        }

        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        }

        if (self->unk_4E4 & 0x20) {
            CutsceneManager_Queue(self->csId, 1);
        }
    } else {
        self->unk_4E4 &= ~0x20;
    }
}

void func_80B525E0(EnGk* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->unk_31C = 0xE92;
        Message_StartTextbox(play, self->unk_31C, &self->actor);
        self->actionFunc = func_80B52430;
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
    }
}

void FUN_00322344(EnGk* self, PlayState* play) {
    FUN_00240c08(&self->skelAnime, D_0067746C[self->animIndex].animation);

    switch (self->animIndex) {
        case ENGK_ANIM_0:
            self->animIndex = ENGK_ANIM_2;
            FUN_00503698(&self->skelAnime, D_0067746C, ENGK_ANIM_2);
            self->actionFunc = FUN_00243c5c;
            break;

        case ENGK_ANIM_2:
            self->animIndex = ENGK_ANIM_0;
            FUN_00503698(&self->skelAnime, D_0067746C, ENGK_ANIM_0);
            self->actionFunc = FUN_005463b0;
            break;
    }
}

void FUN_005463b0(EnGk* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (play->csCtx.state == CS_STATE_IDLE) {
        func_80B51410(self, play);
    }

    if (!func_80B50854(self, play)) {
        if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
            SET_WEEKEVENTREG(WEEKEVENTREG_24_80);
            self->actionFunc = FUN_00322344;
        } else if ((self->actor.xzDistToPlayer < 100.0f) || self->actor.isLockedOn) {
            Actor_OfferTalkNearColChkInfoCylinder(&self->actor, play);
            if (player->transformation == PLAYER_FORM_GORON) {
                self->actor.textId = 0xE74;
            } else {
                self->actor.textId = 0xE76;
            }
        }

        if (self->unk_4E4 & 2) {
            if ((play->msgCtx.ocarinaMode != OCARINA_MODE_ACTIVE) && (play->msgCtx.ocarinaMode != OCARINA_MODE_EVENT) &&
                (play->csCtx.state == CS_STATE_IDLE)) {
                FUN_00486f04(&self->actor.world.pos, 0x1000552);
            }
        } else {
            self->unk_4E4 |= 2;
        }
    }
}
}
