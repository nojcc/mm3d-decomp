/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Stone_heishi/z_en_stone_heishi.c.
 * func_80BC9E50 steps the skeleton with FUN_004cfab0. When anim 10 ends it restarts as anim 0; mm has no
 * anim 10 and does not restart one here. It does not queue the Bombers' notebook. `this` is `self`.
 * FUN_004bbbb4 (mm's EnStoneheishi_Destroy) also frees the skeleton (0x4BBBD8). */
#include "game/actors/En_Stone_Heishi/z_en_stone_heishi.h"

extern "C" {

void func_80BC9E50(EnStoneheishi* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime) && (self->animIndex == 10)) {
        EnStoneheishi_ChangeAnim(self, 0);
    }

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->action = EN_STONE_ACTION_1;
        self->actionFunc = func_80BC9680;
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 400.0f, 400.0f, PLAYER_IA_MINUS1);
    }
}

// 0x4BBBB4, mm's EnStoneheishi_Destroy by the destroy slot of the actor's profile (0x683D34).
void FUN_004bbbb4(Actor* thisx, PlayState* play) {
    EnStoneheishi* self = (EnStoneheishi*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
