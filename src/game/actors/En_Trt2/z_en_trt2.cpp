/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Trt2/z_en_trt2.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and two of MM3D's: the message
 * window closes with FUN_001d17fc, and func_80AD46F8 (static: MM3D inlines it) stops the bobbing between its heights,
 * comparing as `pos.y > home.y + 60.0f` where mm writes `home.y + 60.0f < pos.y`. func_80AD4B08 (static: MM3D
 * inlines it in func_80AD381C) returns from inside its if, where mm assigns a local in an if/else: armcc puts a
 * nop after the compare and loads the 0 late for mm's form. */
#include "game/actors/En_Trt2/z_en_trt2.h"

extern "C" {

void func_80AD4110(EnTrt2* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->unk_FE8 = 0x84C;
        Message_ContinueTextbox(play, self->unk_FE8);
        self->unk_FF2 = 10;
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
    }
}

void func_80AD40AC(EnTrt2* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_DONE) && Message_ShouldAdvance(play)) {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
        self->unk_FF2 = 13;
    }
}
void func_80AD3EF0(EnTrt2* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (talkState == TEXT_STATE_DONE) {
        if (Message_ShouldAdvance(play)) {
            if ((Inventory_HasEmptyBottle() && !CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_RED_POTION_FOR_KOUME)) ||
                !CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_KOTAKE_BOTTLE)) {
                self->unk_FF2 = 12;
            } else {
                SET_WEEKEVENTREG(WEEKEVENTREG_FAILED_RECEIVED_RED_POTION_FOR_KOUME_WOODS);
                self->unk_FE8 = 0x88E;
                Message_StartTextbox(play, self->unk_FE8, &self->actor);
                self->unk_FF2 = 10;
            }
        }
    } else if ((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        FUN_001d17fc(MessageMgr_Get()->window, 1);
        self->unk_FF2 = 12;
    }
}

static void func_80AD46F8(EnTrt2* self) {
    if (self->actor.world.pos.y > (self->actor.home.pos.y + 60.0f)) {
        self->actor.velocity.y = -0.2f;
    } else if (self->actor.world.pos.y <= (self->actor.home.pos.y + 50.0f)) {
        self->actor.velocity.y = 0.2f;
    } else {
        self->actor.velocity.y = 0.0f;
    }
}

#ifdef NON_MATCHING
// 18 words off, 1 word short: the game reads skelAnime.endFrame through &skelAnime (add, vldr) and forms &skelAnime
// again for the call, as EnPoh and EnDekubaba read their play speed; an inline getter does not reproduce it.
void func_80AD3A24(EnTrt2* self, PlayState* play) {
    func_80AD46F8(self);
    if (self->actor.speed > 0.05f) {
        Math_ApproachF(&self->actor.speed, 0.0f, 0.2f, 1.0f);
    } else if (FUN_0022dc60(&self->skelAnime, self->skelAnime.endFrame, 2.0f / 3)) {
        self->unk_FEE = FUN_001f7488(100, 50);
        EnTrt2_ChangeAnim(&self->skelAnime, sEnTrt2AnimationInfo, TRT2_ANIM_HOVER);
        self->unk_FF2 = 4;
    }
    Actor_MoveWithGravity(&self->actor);
}
#endif

void func_80AD3CEC(EnTrt2* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    func_80AD46F8(self);
    if (self->unk_1018) {
        Message_StartTextbox(play, self->unk_FE8, &self->actor);
        self->unk_1018 = false;
    } else if ((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        FUN_001d17fc(MessageMgr_Get()->window, 1);
        EnTrt2_ChangeAnim(&self->skelAnime, sEnTrt2AnimationInfo, TRT2_ANIM_HOVER);
        self->unk_FF2 = 4;
    }
}

#ifdef NON_MATCHING
// func_80AD417C with func_80AD349C and func_80AD3DA4, which it inlines: 10 words off, unk_FE8 and 0x84B loaded into
// r2 and r1 the other way round. MM3D closes the window with FUN_001d17fc and still sets msgCtx.stateTimer to 4.
static void func_80AD349C(EnTrt2* self) {
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_FAILED_RECEIVED_RED_POTION_FOR_KOUME_WOODS) &&
        !CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_RED_POTION_FOR_KOUME)) {
        self->unk_FE8 = 0x88F;
    } else if (self->unk_FE8 == 0) {
        self->unk_FE8 = 0x84B;
    } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_KOUME_INJURED)) {
        self->unk_FE8 = 0x838;
    } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_KOUME_KIOSK_EMPTY)) {
        self->unk_FE8 = 0x84D;
    } else {
        self->unk_FE8 = 0x849;
    }
}

static void func_80AD3DA4(EnTrt2* self, PlayState* play) {
    self->actor.velocity.y = 0.0f;
    Message_StartTextbox(play, self->unk_FE8, &self->actor);

    if (self->unk_FE8 == 0x838) {
        self->unk_FF2 = 11;
        return;
    } else if (self->unk_FE8 == 0x88F) {
        if (Inventory_HasEmptyBottle()) {
            self->unk_FF2 = 11;
        } else {
            self->unk_FF2 = 10;
        }
    } else {
        self->unk_FF2 = 10;
    }
}

void func_80AD417C(EnTrt2* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if (self->unk_FE8 == 0x84B) {
            func_80AD349C(self);
            func_80AD3DA4(self, play);
        } else {
            FUN_001d17fc(MessageMgr_Get()->window, 1);
            play->msgCtx.stateTimer = 4;
            if (self->unk_FE8 == 0x84C) {
                EnTrt2_ChangeAnim(&self->skelAnime, sEnTrt2AnimationInfo, TRT2_ANIM_HOVER);
                self->path = FUN_00333eb4(play, ENTRT2_GET_PATH_INDEX(&self->actor), ENTRT2_PATH_INDEX_NONE);
                self->unk_FF2 = 18;
            } else if (self->unk_FE8 == 0x88F) {
                self->unk_FE8 = 0x88E;
                Message_StartTextbox(play, self->unk_FE8, &self->actor);
            } else {
                self->actor.textId = 0;
                self->unk_FF2 = 15;
            }
        }
    }
}
#endif

static s32 func_80AD4B08(PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (SurfaceType_GetSceneExitIndex(&play->colCtx, player->actor.floorPoly, player->actor.floorBgId) == 0x15) {
        return true;
    }
    return false;
}

void func_80AD381C(EnTrt2* self, PlayState* play) {
    if ((CURRENT_DAY == 2) || (CURRENT_DAY == 3)) {
        if (func_80AD4B08(play) == 1) {
            self->actor.world.pos.y -= 50.0f;
            self->unk_1019 = 0;
            self->unk_FF2 = 0;
            self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
            self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        }
    } else {
        Actor_Kill(&self->actor);
    }
}
}
