/* armcc 5.04 b82 matched TU. */
/* FUN_004439cc (0x4439CC): starts the warp's cutscene when it is next in the queue. Written from the game's code. */
#include "global.h"

typedef struct Unk4439CC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x640];
    /* 0x838 */ void* unk_838;
    /* 0x83C */ char unk_83C[0x68];
    /* 0x8A4 */ s16 unk_8A4;
    /* 0x8A6 */ char unk_8A6[0xC];
    /* 0x8B2 */ s16 csId;
} Unk4439CC;

extern "C" {

void FUN_004439cc(Unk4439CC* self) {
    if (CutsceneManager_IsNext(self->csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->csId, &self->actor);
        FUN_002f6dcc(self, 4);
        self->unk_8A4 = 30;
        self->unk_838 = (void*)FUN_0054f770;
    } else {
        CutsceneManager_Queue(self->csId, 1);
    }
}
}
