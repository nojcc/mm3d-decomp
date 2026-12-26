/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Trt/z_en_trt.c.
 * EnTrt_IdleSleeping, in its own unit so the matched functions in the other units stay as they are. `this` is
 * `self`.
 * MM3D's:
 * - The talk area is x -68 to 40 and z -19 to 50 (mm -50 to -25 and -19 to 30), and the talk timer is 68 (mm 45).
 * - When the timer ends while Kotake sleeps, the half-awake animation plays for 60 frames (mm 40). When it ends in
 *   another animation, Kotake falls asleep again for FUN_001f7488(150, 100) * 3 / 2 frames, with the eyes closed
 *   (FUN_0026b174) and no text. mm always goes on to half awake.
 * - The snore plays only in the sleeping animation. */
#include "game/actors/En_Trt/z_en_trt.h"

extern "C" {

void EnTrt_IdleSleeping(EnTrt* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_FAILED_RECEIVED_RED_POTION_FOR_KOUME_SHOP) &&
        !CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_RED_POTION_FOR_KOUME)) {
        self->textId = 0x88F;
    } else if (!(self->flags & ENTRT_TALKED)) {
        self->textId = 0x834;
    } else {
        self->textId = 0x83E;
    }
    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_GAVE_KOTAKE_MUSHROOM)) {
        self->talkOptionTextId = 0x845;
    } else if (self->flags & ENTRT_GIVEN_MUSHROOM) {
        self->talkOptionTextId = 0x882;
    } else {
        self->talkOptionTextId = 0x885;
    }
    self->prevTextId = self->textId;

    if ((player->transformation == PLAYER_FORM_GORON) || (player->transformation == PLAYER_FORM_ZORA) ||
        (player->transformation == PLAYER_FORM_DEKU)) {
        self->textId = 0x850;
    }
    if (Player_GetMask(play) == PLAYER_MASK_SCENTS) {
        self->textId = 0x890;
    }
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (player->transformation == PLAYER_FORM_HUMAN) {
            self->flags |= ENTRT_TALKED;
        }
        if (self->cutsceneState == ENTRT_CUTSCENESTATE_STOPPED) {
            if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
                CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
            }
            self->csId = self->lookForwardCutscene;
            CutsceneManager_Queue(self->csId, 1);
            self->cutsceneState = ENTRT_CUTSCENESTATE_WAITING;
        }
        player->stateFlags2 |= PLAYER_STATE2_20000000;
        self->timer = 68;
        self->actionFunc = EnTrt_BeginInteraction;
    } else if (((player->actor.world.pos.x >= -68.0f) && (player->actor.world.pos.x <= 40.0f)) &&
               ((player->actor.world.pos.z >= -19.0f) && (player->actor.world.pos.z <= 50.0f))) {
        Actor_OfferTalk(&self->actor, play, 200.0f);
    }
    if (DECR(self->timer) == 0) {
        if (self->animIndex == TRT_ANIM_SLEEPING) {
            self->timer = 60;
            EnTrt_ChangeAnim(&self->skelAnime, sEnTrtAnimationInfo, TRT_ANIM_HALF_AWAKE);
            self->animIndex = TRT_ANIM_HALF_AWAKE;
            self->actionFunc = EnTrt_IdleAwake;
            self->blinkFunc = EnTrt_OpenThenCloseEyes;
        } else {
            self->timer = FUN_001f7488(150, 100) * 3.0f / 2.0f + 0.5f;
            EnTrt_ChangeAnim(&self->skelAnime, sEnTrtAnimationInfo, TRT_ANIM_SLEEPING);
            self->animIndex = TRT_ANIM_SLEEPING;
            self->sleepSoundTimer = 15;
            self->actor.textId = 0;
            self->blinkFunc = FUN_0026b174;
        }
    }
    if ((DECR(self->sleepSoundTimer) == 0) && (self->animIndex == TRT_ANIM_SLEEPING)) {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_KOTAKE_SLEEP);
    }
}
}
