/* armcc 5.04 b82 matched TU. */
/* FUN_00169b44 (0x169B44): drops the room context's file request, both rooms and its two models, then runs on into
 * FUN_00169bcc. The models are reached through play (0x169B78), the rest through roomCtx; PlayState's room context
 * starts at roomNum. Written from the game's code. */
#include "global.h"
#include "unk_1f5998.h"
#include "grezzo/class_00639d78.h"

extern "C" {

void FUN_00169b44(PlayState* play, Unk169B44RoomCtx* roomCtx) {
    Unk169B44RoomCtx* playRoomCtx;

    FUN_001de154(roomCtx->unk_D0);
    roomCtx->unk_D0 = NULL;
    FUN_0022e1d4(play, &roomCtx->curRoom);
    FUN_0022e1d4(play, &roomCtx->prevRoom);

    playRoomCtx = (Unk169B44RoomCtx*)&play->roomNum;
    for (u32 i = 0; i < 2; i++) {
        if (playRoomCtx->unk_C8[i] != NULL) {
            FUN_001ee4b4(FUN_001f19e8(), playRoomCtx->unk_C8[i]);
            playRoomCtx->unk_C8[i] = NULL;
        }
    }
    roomCtx->unk_E4 = 0;
    roomCtx->unk_E5 = 0;
    FUN_00169bcc(roomCtx, NULL);
}
}
