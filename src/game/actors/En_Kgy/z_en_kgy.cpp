/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kgy/z_en_kgy.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d; func_80B40E18 is static here
 * because MM3D inlines it. */
#include "game/actors/En_Kgy/z_en_kgy.h"

extern "C" {

static void func_80B40E18(EnKgy* self, u16 textId) {
    if (self->zubora != NULL) {
        self->zubora->actor.textId = textId;
    }
}

void func_80B41CBC(EnKgy* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        func_80B40E18(self, self->actor.textId);
        self->actionFunc = func_80B41E18;
        func_80B411DC(self, play, 4);
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
    }
}

void func_80B41C54(EnKgy* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    if (Actor_TextboxIsClosing(&self->actor, play)) {
        self->actionFunc = func_80B41C30;
        self->actor.flags &= ~ACTOR_FLAG_TALK;
    }
    func_80B40EE8(self, play);
}

void func_80B41A48(EnKgy* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    if (self->unk_2E4 > 0) {
        self->unk_2E4--;
    } else {
        play->nextEntrance = play->setupExitList[ENKGY_GET_1F(&self->actor)];
        play->transitionTrigger = TRANS_TRIGGER_START;
    }
}
}
