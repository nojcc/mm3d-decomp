/* armcc 5.04 b82 matched TU. */
/* FUN_004ff9ac (0x4FF9AC): counts down, then starts the room's cutscene and FUN_004f8064, or queues it. Written from
 * the game's code. */
#include "global.h"

typedef void (*Unk4FF9ACActionFunc)(struct Unk4FF9AC* self, PlayState* play);

typedef struct Unk4FF9AC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xD04];
    /* 0xEFC */ Unk4FF9ACActionFunc actionFunc;
    /* 0xF00 */ s16 timer;
} Unk4FF9AC;

extern "C" {

void FUN_004ff9ac(Actor* thisx, PlayState* play) {
    Unk4FF9AC* self = (Unk4FF9AC*)thisx;

    if (self->timer > 0) {
        self->timer--;
    } else if (CutsceneManager_IsNext(play->unk_10FD4, 0)) {
        CutsceneManager_StartWithPlayerCs(play->unk_10FD4, &self->actor);
        play->unk_10EF4 = 2;
        self->timer = 240;
        self->actionFunc = FUN_004f8064;
    } else {
        CutsceneManager_Queue(play->unk_10FD4, 1);
    }
}
}
