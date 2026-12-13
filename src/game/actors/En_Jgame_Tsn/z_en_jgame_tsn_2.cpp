/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jgame_Tsn/z_en_jgame_tsn.c.
 * EnJgameTsn_AfterReward. Its own file, so the reward function stays as it is.
 * MM3D's: the text is 0x10A4, stored in textId, the talk setup is EnJgameTsn_SetupTalk, and the
 * talk queues bombers notebook event 0x1D. The offer distance is 200. */
#include "game/actors/En_Jgame_Tsn/z_en_jgame_tsn.h"

extern "C" {

void EnJgameTsn_AfterReward(EnJgameTsn* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_StartTextbox(play, 0x10A4, &self->actor);
        self->textId = 0x10A4;
        EnJgameTsn_SetupTalk(self);
        Message_BombersNotebookQueueEvent(play, 0x1D, self->textId);
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 200.0f, PLAYER_IA_MINUS1);
    }
}
}
