/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ma4/z_en_ma4.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. EnMa4_SetupDialogueHandler is
 * static: MM3D inlines it.
 * EnMa4_OverrideLimbDraw: MM3D's callback takes the limb's matrix in place of mm's rot, and where mm adds to rot->x
 * and rot->z it calls FUN_0021e974 and FUN_0022ae28 on the matrix (0x2F01C4-0x2F01F8, 0x2F0218-0x2F0254). The head is
 * limb 12 and the torso limb 11 (0x2F0194, 0x2F01AC).
 * FUN_004da640 (0x4DA640) is mm's EnMa4_HorsebackGameTalking. */
#include "game/actors/En_Ma4/z_en_ma4.h"

extern "C" {

static void EnMa4_SetupDialogueHandler(EnMa4* self) {
    if (self->type != MA4_TYPE_ALIENS_WON) {
        EnMa4_ChangeAnim(self, ENMA4_ANIM_1);
    } else {
        EnMa4_ChangeAnim(self, ENMA4_ANIM_15);
    }
    self->actionFunc = EnMa4_DialogueHandler;
}

void FUN_004da640(EnMa4* self, PlayState* play) {
    if (Actor_TextboxIsClosing(&self->actor, play)) {
        self->actionFunc = EnMa4_HorsebackGameWait;
    }
}

void EnMa4_EndEponasSongCs(EnMa4* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        player->stateFlags1 &= ~PLAYER_STATE1_20;
        Message_StartTextbox(play, 0x334C, &self->actor);
        self->textId = 0x334C;
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        EnMa4_SetupDialogueHandler(self);
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 200.0f, PLAYER_IA_MINUS1);
    }
}

#ifdef NON_MATCHING
// 9 words off: the game forms sCueId's address (play + 0x10FEC) once in r6 and reads it at offset 0; armcc adds
// 0x10F00 and reads it at +0xEC. The cue id is compared first (chosen because it matches).
static void EnMa4_SetupEndEponasSongCs(EnMa4* self) {
    self->actionFunc = EnMa4_EndEponasSongCs;
}

void EnMa4_EponasSongCs(EnMa4* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_120)) {
        s32 cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_120);

        if (play->csCtx.curFrame == play->csCtx.actorCues[cueChannel]->startFrame) {
            if (play->csCtx.actorCues[cueChannel]->id != play->sMa4CueId) {
                play->sMa4CueId = play->csCtx.actorCues[cueChannel]->id;
                self->animTimer = 0;

                switch (play->csCtx.actorCues[cueChannel]->id) {
                    case 1:
                        self->hasBow = true;
                        EnMa4_ChangeAnim(self, ENMA4_ANIM_1);
                        break;

                    case 2:
                        self->hasBow = false;
                        EnMa4_ChangeAnim(self, ENMA4_ANIM_4);
                        break;

                    default:
                        break;
                }
            }
        }

        Cutscene_ActorTranslateAndYaw(&self->actor, play, cueChannel);
        if ((play->sMa4CueId == 2) && (self->animTimer == 0) &&
            FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
            EnMa4_ChangeAnim(self, ENMA4_ANIM_7);
        }
    } else {
        Player* player = GET_PLAYER(play);

        player->stateFlags1 |= PLAYER_STATE1_20;
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 200.0f, PLAYER_IA_MINUS1);
        play->sMa4CueId = 99;
        self->hasBow = true;
        EnMa4_SetupEndEponasSongCs(self);
    }
}
#endif

s32 EnMa4_OverrideLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnMa4* self = (EnMa4*)thisx;
    Vec3s limbRot;

    if (limbIndex == ROMANI_LIMB_HEAD) {
        limbRot = self->interactInfo.headRot;
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(limbRot.y));
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(limbRot.x));
    }
    if (limbIndex == ROMANI_LIMB_TORSO) {
        limbRot = self->interactInfo.torsoRot;
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(-limbRot.y));
        FUN_0022ae28(mtx, MTXMODE_APPLY, BINANG_TO_RAD(-limbRot.x));
    }

    return false;
}
}
