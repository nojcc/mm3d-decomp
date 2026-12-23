/* armcc 5.04 b82 matched TU. */
/* FUN_0036909c (0x36909C): frees its models and stops its three animations. Written from the game's code. */
#include "global.h"

struct Unk36909C {
    char unk_00[0x40];
};
struct Unk36909CModel {
    void* model;
    char p[0x3C];
};
struct Unk36909CAnim {
    char p[0xA4];
};
struct Unk36909CA { /* 0x000 */
    Actor actor;
    void* unk_1F8;
    Unk36909CAnim anims[3];
    char p[0x430 - 0x1FC - 3 * 0xA4];
    Unk36909CModel models[20];
};

extern "C" {

void FUN_0036909c(Actor* thisx, PlayState* play) {
    Unk36909CA* self = (Unk36909CA*)thisx;
    s32 i;

    for (i = 0; i < 20; i++) {
        func_0048E654(&self->models[i].model);
    }
    for (i = 0; i < 3; i++) {
        ((AnimPlayer*)&self->anims[i])->AnimPlayer::~AnimPlayer();
    }
    FUN_004d196c(thisx, &self->unk_1F8, NULL);
}
}
