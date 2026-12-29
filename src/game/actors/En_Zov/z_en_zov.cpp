/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zov/z_en_zov.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the head check's
 * position: MM3D passes a Vec3f of its own at +0xD6C where mm passes actor.focus.pos.
 * Other MM3D differences:
 * - func_80BD19FC sets unk_2EE to 5 where mm sets 3, and its Animation_OnFrame test is FUN_004cfac0 with MM3D's
 *   third argument, 2.0f / 3;
 * - func_80BD187C's text 0x1023 also leaves animation index 15 (MM3D's; mm has 14 animations) running, where mm
 *   tests only LULU_ANIM_PUT_HANDS_DOWN_2 and LULU_ANIM_PUT_HANDS_DOWN; it reads the text id with
 *   Message_GetCurrentTextId where mm reads play->msgCtx.currentTextId. */
#include "game/actors/En_Zov/z_en_zov.h"
#include "game/actors/En_Elf/z_en_elf.h"

extern "C" {

s32 EnZov_ValidatePictograph(PlayState* play, Actor* thisx) {
    s32 ret;
    EnZov* self = (EnZov*)thisx;

    ret = Snap_ValidatePictograph(play, &self->actor, PICTO_VALID_LULU_HEAD, &self->unk_D6C, &self->actor.shape.rot,
                                  10.0f, 300.0f, -1);
    ret |= Snap_ValidatePictograph(play, &self->actor, PICTO_VALID_LULU_RIGHT_ARM, &self->unk_308,
                                   &self->actor.shape.rot, 50.0f, 160.0f, 0x3000);
    ret |= Snap_ValidatePictograph(play, &self->actor, PICTO_VALID_LULU_LEFT_ARM, &self->unk_314,
                                   &self->actor.shape.rot, 50.0f, 160.0f, 0x3000);
    return ret;
}

static void func_80BD13DC(EnZov* self) {
    if (self->csIdIndex != -1) {
        if (CutsceneManager_GetCurrentCsId() == self->csIdList[self->csIdIndex]) {
            CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
        }
        self->csIdIndex = -1;
    }
}

static void EnZov_ChangeAnimMorph(EnZov* self, s16 animIndex, u8 animMode) {
    EnZov_ChangeAnim(self, animIndex, animMode, 5.0f);
}

void func_80BD187C(EnZov* self, PlayState* play) {
    func_80BD1764(self);

    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_EVENT:
            if (Message_ShouldAdvance(play)) {
                switch (Message_GetCurrentTextId()) {
                    case 0x1022:
                        Message_ContinueTextbox(play, 0x1023);
                        break;

                    case 0x1023:
                        if ((self->animIndex != LULU_ANIM_PUT_HANDS_DOWN_2) &&
                            (self->animIndex != LULU_ANIM_PUT_HANDS_DOWN) && (self->animIndex != 15)) {
                            EnZov_ChangeAnimMorph(self, LULU_ANIM_PUT_HANDS_DOWN, ANIMMODE_ONCE);
                        }
                        Message_CloseTextbox(play);
                        self->actionFunc = func_80BD1C84;
                        break;

                    case 0x1024:
                        if (self->animIndex != LULU_ANIM_PUT_HANDS_DOWN_2) {
                            EnZov_ChangeAnimMorph(self, LULU_ANIM_LOOK_DOWN, ANIMMODE_LOOP);
                        }
                        Message_CloseTextbox(play);
                        self->actionFunc = func_80BD1C84;
                        break;

                    default:
                        self->unk_320 &= ~1;
                        EnZov_ChangeAnimMorph(self, LULU_ANIM_LOOK_DOWN, ANIMMODE_LOOP);
                        Message_CloseTextbox(play);
                        self->actionFunc = func_80BD1C84;
                        break;
                }
            }
            break;

        case TEXT_STATE_CLOSING:
            Message_CloseTextbox(play);
            self->actionFunc = func_80BD1C84;
            self->unk_320 &= ~1;
            EnZov_ChangeAnimMorph(self, LULU_ANIM_LOOK_DOWN, ANIMMODE_LOOP);
            break;
    }
}

void func_80BD19FC(EnZov* self, PlayState* play) {
    func_80BD1764(self);
    if (self->animIndex == LULU_ANIM_LOOK_DOWN) {
        if (!(self->unk_320 & 2)) {
            self->unk_320 |= 2;
            self->unk_2EE = 5;
        }

        if (self->unk_324 > 0) {
            self->unk_324--;
        } else {
            func_80BD13DC(self);
            Message_StartTextbox(play, 0x1021, &self->actor);
            ((EnElf*)(GET_PLAYER(play)->tatlActor))->unk_264 |= 4;
            Actor_ChangeFocus(&self->actor, play, GET_PLAYER(play)->tatlActor);
            self->actionFunc = func_80BD187C;
        }
    } else if (FUN_004cfac0(&self->skelAnime, 10.0f, 2.0f / 3)) {
        self->unk_320 &= ~2;
        self->unk_2EE = 5;
    }
}

static s32 func_80BD1AE0(EnZov* self, PlayState* play) {
    func_80BD1764(self);

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_504)) {
        s16 cueId = play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_504)]->id;

        if (self->cueId != cueId) {
            self->cueId = cueId;
            switch (self->cueId) {
                case 1:
                    EnZov_ChangeAnimMorph(self, LULU_ANIM_LOOK_DOWN, ANIMMODE_LOOP);
                    break;

                case 2:
                    EnZov_ChangeAnimMorph(self, LULU_ANIM_SING_START, ANIMMODE_ONCE);
                    self->unk_320 |= 0x10;
                    break;

                case 3:
                    EnZov_ChangeAnim(self, LULU_ANIM_LOOK_FORWARDS_AND_LEFT, ANIMMODE_ONCE, 0.0f);
                    break;

                case 4:
                    EnZov_ChangeAnimMorph(self, LULU_ANIM_TURN_AND_WALK, ANIMMODE_ONCE);
                    break;
            }
        }
        return true;
    }

    return false;
}

void func_80BD1BF0(EnZov* self, PlayState* play) {
    if (!func_80BD1AE0(self, play)) {
        EnZov_ChangeAnimMorph(self, LULU_ANIM_LOOK_DOWN, ANIMMODE_LOOP);
        self->actionFunc = func_80BD1C84;
    }
}

void func_80BD1C38(EnZov* self, PlayState* play) {
    if (func_80BD1AE0(self, play)) {
        Cutscene_ActorTranslateAndYaw(&self->actor, play, Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_504));
    }
}
}
