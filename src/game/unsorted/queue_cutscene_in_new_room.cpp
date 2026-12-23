/* armcc 5.04 b82 matched TU. */
/* FUN_00444054 (0x444054): lets the player go and queues its cutscene, keeping the action it left. Written from the
 * game's code. */
#include "global.h"

struct Unk444054;
typedef void (*Unk444054ActionFunc)(struct Unk444054* self, PlayState* play);

typedef struct Unk444054 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8C];
    /* 0x284 */ Unk444054ActionFunc actionFunc;
    /* 0x288 */ Unk444054ActionFunc prevActionFunc;
    /* 0x28C */ char unk_28C[0x890];
    /* 0xB1C */ s16 csId;
} Unk444054;

extern "C" {

void FUN_00444054(Unk444054* self, PlayState* play) {
    if (play->prevRoomNum == -1) {
        Player* player = GET_PLAYER(play);

        player->stateFlags1 &= ~0x20;
        if (CutsceneManager_GetCurrentCsId() == 125) {
            CutsceneManager_Stop(125);
        }
        if (self->actor.colChkInfo.health == 0) {
            self->csId = self->actor.csId;
        }
        CutsceneManager_Queue(self->csId, 1);
        self->prevActionFunc = self->actionFunc;
        self->actor.speed = 0.0f;
        self->actionFunc = (Unk444054ActionFunc)FUN_003e6c58;
    }
}
}
