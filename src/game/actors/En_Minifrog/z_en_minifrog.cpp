/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Minifrog/z_en_minifrog.c. Function bodies unchanged but for `this`, which is `self` in C++
 * as in zeldaret/oot3d, and MM3D's EnMinifrog_EndChoir: its EnMinifrog_TurnToPlayer, static because MM3D inlines it,
 * takes play and turns only while flags' 0x400 is clear or the player has no csAction (mm's always turns), and once
 * the talk is accepted it queues Bombers' Notebook events 190 and 191. */
#include "game/actors/En_Minifrog/z_en_minifrog.h"

extern "C" {

void EnMinifrog_UpdateMissingFrog(Actor* thisx, PlayState* play) {
    EnMinifrog* self = (EnMinifrog*)thisx;
    EnMinifrog* missingFrog;

    missingFrog = self->frog;
    if ((missingFrog != NULL) && (missingFrog->actor.home.rot.z == (self->actor.params & 0xF))) {
        missingFrog->frog = self;
    }
}

static void EnMinifrog_TurnToPlayer(EnMinifrog* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (!(self->flags & 0x400) || (player->csAction == 0)) {
        Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x400);
        self->actor.world.rot.y = self->actor.shape.rot.y;
    }
}

void EnMinifrog_EndChoir(EnMinifrog* self, PlayState* play) {
    EnMinifrog_TurnToPlayer(self, play);
    EnMinifrog_Jump(self);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_StartTextbox(play, 0xD7E, &self->actor);
        self->actionFunc = EnMinifrog_YellowFrogDialog;
        Message_BombersNotebookQueueEvent(play, 190, -1);
        Message_BombersNotebookQueueEvent(play, 191, -1);
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
    }
}
}
