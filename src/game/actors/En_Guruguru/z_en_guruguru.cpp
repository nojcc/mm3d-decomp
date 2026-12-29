/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Guruguru/z_en_guruguru.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: after setting
 * actor.textId, func_80BC7440 keeps the text index and id in two fields of MM3D's own (unk_AAE and unk_AAC). textIDs is
 * placed at its address (symbols/data.csv). */
#include "game/actors/En_Guruguru/z_en_guruguru.h"

extern "C" {

static u16 textIDs[] = { 0x292A, 0x292B, 0x292C, 0x292D, 0x292E, 0x292F, 0x2930, 0x2931, 0x2932, 0x2933,
                         0x2934, 0x2935, 0x2936, 0x294D, 0x294E, 0x5DCC, 0x5DCD, 0x5DCE, 0x5DCF };

void func_80BC7440(EnGuruguru* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        self->textIdIndex++;
        self->actor.textId = textIDs[self->textIdIndex];
        self->unk_AAE = self->textIdIndex;
        self->unk_AAC = self->actor.textId;
        Audio_MuteSeqPlayerBgmSub(true);
        Actor_OfferTalkExchange(&self->actor, play, 400.0f, 400.0f, PLAYER_IA_MINUS1);
        self->unk268 = 0;
        SET_WEEKEVENTREG(WEEKEVENTREG_38_40);
        self->actionFunc = func_80BC7520;
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_MASK_BREMEN, 300.0f, 300.0f);
    }
}

#ifdef NON_MATCHING
// 2 words off: the first two loads of the angles are in the other order (0x56F8CC). MM3D's: the text's index and id are
// kept in unk_AAE and unk_AAC (0x56F7C0), text 15 is said to the troupe leader's mask in the alley (0x56F80C), and the
// player has to face the actor within 0x4000 too (0x56F8CC to 0x56F910).
static void func_80BC701C(EnGuruguru* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if ((self->unk268 != 0) &&
        ((player->transformation == PLAYER_FORM_HUMAN) || (player->transformation == PLAYER_FORM_DEKU))) {
        self->headZRotTarget = 5000;
    }

    self->unk266 = 1;
    self->unk272 = 1;
    self->actionFunc = func_80BC7068;
}

void func_80BC6F14(EnGuruguru* self, PlayState* play) {
    s16 yaw;
    s16 yawTemp;

    FUN_004cfab0(&self->skelAnime);
    if (self->unk270 != 0) {
        Player* player = GET_PLAYER(play);

        self->textIdIndex = 3;
        self->unk_AAE = 3;
        if (player->transformation == PLAYER_FORM_DEKU) {
            self->textIdIndex = 13;
            self->unk_AAE = 13;
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_79_04)) {
                self->textIdIndex = 14;
                self->unk_AAE = 14;
            }
        }

        self->actor.textId = textIDs[self->textIdIndex];
        self->unk_AAC = self->actor.textId;
    }

    if ((gCommonData.save.unk_12CC & 0x20) && (Player_GetMask(play) == PLAYER_MASK_CIRCUS_LEADER) &&
        (play->sceneNum == SCENE_ALLEY)) {
        if (self->textIdIndex != 15) {
            self->unk_AAE = self->textIdIndex;
            self->unk_AAC = self->actor.textId;
            self->textIdIndex = 15;
            self->actor.textId = textIDs[self->textIdIndex];
        }
    } else {
        self->textIdIndex = self->unk_AAE;
        self->actor.textId = self->unk_AAC;
    }

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        func_80BC701C(self, play);
    } else {
        Player* player = GET_PLAYER(play);
        s16 yawDiff;

        yawTemp = self->actor.yawTowardsPlayer - self->actor.world.rot.y;
        yaw = ABS_ALT(yawTemp);
        yawTemp = self->actor.yawTowardsPlayer - player->actor.shape.rot.y - 0x8000;
        yawDiff = ABS_ALT(yawTemp);
        if ((yaw <= 0x4000) && (yawDiff <= 0x4000)) {
            Actor_OfferTalk(&self->actor, play, 60.0f);
        }
    }
}
#endif
}
