/* armcc 5.04 b82 matched TU. */
/* FUN_00412c0c (0x412C0C): resets the message fields and starts the window on the text, 0x1705 instead of 0x1709 for
 * player form 3. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_00412c0c(PlayState* play, u16 textId, u8 textBoxPos) {
    Player* player = GET_PLAYER(play);
    MessageContext* msgCtx = &play->msgCtx;

    msgCtx->ocarinaAction = 0xFFFF;
    msgCtx->unk_3AE = 0;
    D_0068924C = 0;
    msgCtx->unk_3B0 = 0;
    msgCtx->unk_3AC = 0;
    if (textId == 0x1709 && player->transformation == 3) {
        textId = 0x1705;
    }
    msgCtx->textId = textId;
    msgCtx->unk_33C = 0;
    msgCtx->talkActor = NULL;
    play->msgCtx.ocarinaMode = 0;
    MessageWindow* window = MessageMgr_Get()->window;
    FUN_001ccddc(window, textId, FUN_001df924(window));
}
}
