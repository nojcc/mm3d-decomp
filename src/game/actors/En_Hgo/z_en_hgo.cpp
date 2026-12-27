/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hgo/z_en_hgo.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. EnHgo_SetupDialogueHandler is
 * static and inlined into EnHgo_Talk; EnHgo_SetupTalk and EnHgo_SetupDoNothing are static and inlined into
 * EnHgo_Init. MM3D's EnHgo_Init builds the skeleton from the object's archive (Actor_GetObjectZARInfo,
 * ZARInfo_GetCMBByIndex and FUN_004c3b88, animation 8) where mm calls SkelAnime_InitFlex, then calls FUN_0021aa14 on
 * the skeleton's model, sets up the face animations at 0xA34 and sets bit 3 of unk_020[0]. EnHgo_SetupTalk calls
 * Actor_ChangeAnimationByInfo2; sCylinderInit, sColChkInfoInit and sAnimationInfo are not from C yet
 * (sEnHgoCylinderInit, sEnHgoColChkInfoInit and sEnHgoAnimationInfo, externs); mm's EnHgo_DoNothing is FUN_0026681c.
 */
#include "game/actors/En_Hgo/z_en_hgo.h"

extern "C" {

static void EnHgo_SetupDoNothing(EnHgo* self) {
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actionFunc = FUN_0026681c;
}

static void EnHgo_SetupTalk(EnHgo* self) {
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnHgoAnimationInfo, HGO_ANIM_ARMS_FOLDED);
    self->actionFunc = EnHgo_Talk;
}

#ifdef NON_MATCHING
// 2 words off. It matches with thisx and self mixed, which is steering (CONTRIBUTING section 6).
void EnHgo_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    EnHgo* self = (EnHgo*)thisx;
    ZARInfo* zarInfo;

    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 36.0f);
    zarInfo = Actor_GetObjectZARInfo(thisx, play);
    FUN_004c3b88(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                 HGO_SKELANIM_ARMS_FOLDED, self->jointTable, self->morphTable, PAMELAS_FATHER_HUMAN_LIMB_MAX);
    FUN_0021aa14(self->skelAnime.model, 2);
    SkelAnime_SetFaceAnimations(self->faceAnims, &self->skelAnime, 0, -1, -1);
    self->actor.unk_020[0] |= 8;
    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, thisx, &sEnHgoCylinderInit);
    CollisionCheck_SetInfo2(&self->actor.colChkInfo, NULL, &sEnHgoColChkInfoInit);
    self->actor.attentionRangeType = ATTENTION_RANGE_6;

    self->eyeIndex = 0;
    self->blinkTimer = 0;
    self->textId = 0;
    self->talkFlags = TALK_FLAG_NONE;
    self->isInCutscene = false;

    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_75_20) || CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_STONE_TOWER_TEMPLE)) {
        EnHgo_SetupTalk(self);
    } else {
        self->actor.draw = NULL;
        EnHgo_SetupDoNothing(self);
    }
}
#endif

static void EnHgo_SetupDialogueHandler(EnHgo* self) {
    self->actionFunc = EnHgo_DefaultDialogueHandler;
}

void EnHgo_Talk(EnHgo* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (Player_GetMask(play) == PLAYER_MASK_GIBDO) {
            if (!(self->talkFlags & TALK_FLAG_HAS_SPOKEN_WITH_GIBDO_MASK)) {
                self->talkFlags |= TALK_FLAG_HAS_SPOKEN_WITH_GIBDO_MASK;
                Message_StartTextbox(play, 0x15A5, &self->actor);
                self->textId = 0x15A5; // That mask is a gibdo

            } else {
                Message_StartTextbox(play, 0x15A7, &self->actor);
                self->textId = 0x15A7; // can I research that mask
            }
        } else if (GET_PLAYER_FORM == PLAYER_FORM_HUMAN) {
            if (!(self->talkFlags & TALK_FLAG_HAS_SPOKEN_WITH_HUMAN)) {
                self->talkFlags |= TALK_FLAG_HAS_SPOKEN_WITH_HUMAN;
                Message_StartTextbox(play, 0x158F, &self->actor);
                self->textId = 0x158F; // Isn't this a fairy
            } else {
                Message_StartTextbox(play, 0x1593, &self->actor);
                self->textId = 0x1593; // Never seen a fairy this lively
            }
        } else {
            if (!(self->talkFlags & TALK_FLAG_HAS_SPOKEN_WITH_OTHER_MASK_FORM)) {
                self->talkFlags |= TALK_FLAG_HAS_SPOKEN_WITH_OTHER_MASK_FORM;
                Message_StartTextbox(play, 0x1595, &self->actor);
                self->textId = 0x1595; // ghost radar is reacting
            } else {
                Message_StartTextbox(play, 0x1598, &self->actor);
                self->textId = 0x1598; // you seem to be similar to a ghost
            }
        }
        EnHgo_SetupDialogueHandler(self);
    } else {
        Actor_OfferTalk(&self->actor, play, 100.0f);
    }
}

} // extern "C"
