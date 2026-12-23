/* armcc 5.04 b82 matched TU. */
/* FUN_003da7dc (0x3DA7DC): answers the player's A press with the text for the day, and writes it in the notebook.
 * Written from the game's code. */
#include "global.h"
#include "game/actors/En_Fsn/z_en_fsn.h"

extern "C" {

s32 FUN_003da7dc(EnFsn* self, PlayState* play, Input* input) {
    if (input->buttonsPressed & 2) {
        if (CURRENT_DAY == 3) {
            self->actor.textId = 0x29DF;
        } else {
            self->actor.textId = 0x29D1;
        }
        Message_StartTextbox(play, self->actor.textId, &self->actor);
        Message_BombersNotebookQueueEvent(play, 3, -1);
        self->actionFunc = FUN_00355f28;
        return true;
    }
    return false;
}
}
