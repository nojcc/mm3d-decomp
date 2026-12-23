/* armcc 5.04 b82 matched TU. */
/* FUN_004d1c10 (0x4D1C10): plays the cutscene of its index, clears a flag and starts FUN_0043fc68, or queues the
 * cutscene. FUN_00503994 (0x503994): plays the cutscene of the play state's index and starts FUN_004ffa2c, or queues
 * the cutscene. Written from the game's code. */
#include "global.h"

typedef void (*Unk4D1C10ActionFunc)(struct Unk4D1C10* self, PlayState* play);

typedef struct Unk4D1C10 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x1200];
    /* 0x13F8 */ u16 flags;
    /* 0x13FA */ char unk_13FA[0x16];
    /* 0x1410 */ s16 csIds[3];
    /* 0x1416 */ s16 csIndex;
    /* 0x1418 */ char unk_1418[0x8];
    /* 0x1420 */ Unk4D1C10ActionFunc actionFunc;
} Unk4D1C10;

typedef void (*Unk503994ActionFunc)(struct Unk503994* self, PlayState* play);

typedef struct Unk503994 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xD04];
    /* 0xEFC */ Unk503994ActionFunc actionFunc;
    /* 0xF00 */ s16 timer;
} Unk503994;

extern "C" {

void FUN_004d1c10(Unk4D1C10* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->csIds[self->csIndex], 0)) {
        CutsceneManager_Start(self->csIds[self->csIndex], &self->actor);
        self->flags &= ~0x40;
        self->actionFunc = FUN_0043fc68;
    } else {
        CutsceneManager_Queue(self->csIds[self->csIndex], 1);
    }
}

void FUN_00503994(Unk503994* self, PlayState* play) {
    if (CutsceneManager_IsNext(play->unk_10FD6, 0)) {
        CutsceneManager_StartWithPlayerCs(play->unk_10FD6, &self->actor);
        play->unk_10EF4 = 3;
        self->timer = 165;
        self->actionFunc = FUN_004ffa2c;
    } else {
        CutsceneManager_Queue(play->unk_10FD6, 1);
    }
}
}
