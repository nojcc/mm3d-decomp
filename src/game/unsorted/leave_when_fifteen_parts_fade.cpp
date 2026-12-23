/* armcc 5.04 b82 matched TU. */
/* FUN_0037c700 (0x37C700): leaves once all of its fifteen parts are done, and tells them to go. Written from the game's
 * code. */
#include "global.h"

struct Unk37C700 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x926];
    /* 0x0B1E */ s16 cleared;
    /* 0x0B20 */ char unk_0B20[0x7E8];
    /* 0x1308 */ Actor* parts[15];
};

extern "C" {

void FUN_0037c700(Unk37C700* self, PlayState* play) {
    s32 done = 0;
    s32 i;

    for (i = 0; i < 15; i++) {
        if (self->parts[i]->shape.shadowAlpha == 0) {
            done++;
        }
    }
    if (self->cleared == 0) {
        FUN_004efda4(play, play->roomNum);
        self->cleared = 1;
    }
    if (done == 15) {
        for (i = 0; i < 15; i++) {
            self->parts[i]->params = 9;
        }
        Actor_Kill(&self->actor);
    }
}
}
