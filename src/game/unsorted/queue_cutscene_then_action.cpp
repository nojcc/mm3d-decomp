/* armcc 5.04 b82 matched TU. */
/* FUN_004ae710 (0x4AE710): queues its cutscene, stops, and starts FUN_003e6c58 after the current action. Written from
 * the game's code. */
#include "global.h"

typedef void (*Unk4AE710ActionFunc)(struct Unk4AE710* self, PlayState* play);

typedef struct Unk4AE710 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8C];
    /* 0x284 */ Unk4AE710ActionFunc actionFunc;
    /* 0x288 */ Unk4AE710ActionFunc prevActionFunc;
    /* 0x28C */ char unk_28C[0x890];
    /* 0xB1C */ s16 csId;
} Unk4AE710;

extern "C" {

void FUN_004ae710(Unk4AE710* self) {
    if (CutsceneManager_GetCurrentCsId() == 0x7D) {
        CutsceneManager_Stop(0x7D);
    }
    if (self->actor.colChkInfo.health == 0) {
        self->csId = self->actor.csId;
    }
    CutsceneManager_Queue(self->csId, 1);
    self->prevActionFunc = self->actionFunc;
    self->actor.speed = 0.0f;
    self->actionFunc = FUN_003e6c58;
}
}
