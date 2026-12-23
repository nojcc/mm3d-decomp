/* armcc 5.04 b82 matched TU. */
/* FUN_0032feb8 (0x32FEB8): takes a mushroom, or says why not. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Trt/z_en_trt.h"

extern "C" {

void FUN_0032feb8(EnTrt* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 itemAction = FUN_0046870c(play, 0);

    if (itemAction > 0) {
        if (itemAction == 30) {
            if (WEEKEVENTREG(53) & 8) {
                player->actor.textId = 0x888;
            } else {
                player->actor.textId = 0x883;
            }
            self->textId = player->actor.textId;
            player->exchangeItemAction = 30;
            self->actionFunc = EnTrt_GetMushroom;
        } else {
            if (self->flags & ENTRT_GIVEN_MUSHROOM) {
                player->actor.textId = 0x88B;
            } else {
                player->actor.textId = 0x886;
            }
            self->textId = player->actor.textId;
            self->actionFunc = EnTrt_Goodbye;
        }
        Message_CloseTextbox(play);
    } else if (itemAction < 0) {
        if (self->flags & ENTRT_GIVEN_MUSHROOM) {
            self->textId = 0x88B;
        } else {
            self->textId = 0x886;
        }
        Message_StartTextbox(play, self->textId, &self->actor);
        self->actionFunc = EnTrt_Goodbye;
    }
}
}
