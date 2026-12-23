/* armcc 5.04 b82 matched TU. */
/* FUN_002d138c (0x2D138C): starts its cutscene, or stops the one the player set and queues its own. Written from the
 * game's code. */
#include "global.h"

typedef void (*Unk2D138CActionFunc)(struct Unk2D138C* self, PlayState* play);

typedef struct Unk2D138C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4F8];
    /* 0x6F0 */ Actor* unk_6F0;
    /* 0x6F4 */ char unk_6F4[0x8];
    /* 0x6FC */ s16 timer;
    /* 0x6FE */ char unk_6FE[0xE];
    /* 0x70C */ Unk2D138CActionFunc actionFunc;
} Unk2D138C;

extern "C" {

void FUN_002d138c(Actor* thisx, PlayState* play) {
    Unk2D138C* self = (Unk2D138C*)thisx;
    Player* player = GET_PLAYER(play);

    if (CutsceneManager_IsNext(thisx->csId, 0)) {
        CutsceneManager_StartWithPlayerCs(thisx->csId, self->unk_6F0);
        self->actionFunc = FUN_002d1ba8;
        return;
    }
    if (self->timer > 0) {
        self->timer--;
    } else if (self->timer == 0) {
        CutsceneManager_Stop(player->unk_11DCE);
        player->unk_11DCE = -1;
        self->timer = -1;
    }
    CutsceneManager_Queue(thisx->csId, 1);
}
}
