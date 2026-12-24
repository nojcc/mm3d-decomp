/* armcc 5.04 b82 matched TU. */
/* FUN_00312638 (0x312638): raises the actor's height for 36 frames. Written from the game's code. */
#include "global.h"

typedef struct Unk312638 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ f32 height;
    /* 0x200 */ char unk_200[0xC];
    /* 0x20C */ s16 timer;
    /* 0x20E */ char unk_20E[0xA];
    /* 0x218 */ void* action;
} Unk312638;

extern "C" {

void FUN_00312638(Unk312638* self, PlayState* play) {
    Actor_PlaySfx_FlaggedCentered2(&self->actor, 0x010002F3);
    if (self->timer != 36) {
        self->timer++;
        self->height = (f32)(self->timer * self->timer) * 4.0f / 1296.0f;
    } else {
        self->action = (void*)FUN_00385a30;
        self->timer = 0;
    }
}
}
