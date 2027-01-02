/* armcc 5.04 b82. */
/* FUN_00169b44 (0x169B44): drops the room context's file request, both rooms and its two models, then runs on into
 * FUN_00169bcc. The models are play->roomModels. The game reaches them through the room context (0x169B78 adds 0xC260,
 * then loads +0xC8). Written from the game's code. It is NON_MATCHING: play->roomModels is 132 bytes, and a pointer to
 * that array is 132 bytes; the game's function is 136. */
#include "global.h"
#include "unk_1f5998.h"
#include "grezzo/class_00639d78.h"

extern "C" {

#ifdef NON_MATCHING
// play->roomModels loads +0xC328. The game adds 0xC260 and loads +0xC8.
void FUN_00169b44(PlayState* play, Unk169B44RoomCtx* roomCtx) {
    FUN_001de154(roomCtx->unk_D0);
    roomCtx->unk_D0 = NULL;
    FUN_0022e1d4(play, &roomCtx->curRoom);
    FUN_0022e1d4(play, &roomCtx->prevRoom);

    for (u32 i = 0; i < 2; i++) {
        if (play->roomModels[i] != NULL) {
            FUN_001ee4b4(FUN_001f19e8(), play->roomModels[i]);
            play->roomModels[i] = NULL;
        }
    }
    roomCtx->unk_E4 = 0;
    roomCtx->unk_E5 = 0;
    FUN_00169bcc(roomCtx, NULL);
}
#endif
}
