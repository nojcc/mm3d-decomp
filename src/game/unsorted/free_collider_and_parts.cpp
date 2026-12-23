/* armcc 5.04 b82 matched TU. */
/* FUN_003ce468 (0x3CE468): frees its collider and models. Written from the game's code. */
#include "global.h"

struct Unk3CE468Part {
    char unk_00[0x38];
    void* model;
};
struct Unk3CE468 {
    /* 0x000 */ Actor actor;
    char unk_1F8[0x24];
    ColliderCylinder collider;
    Unk3CE468Part parts[4];
    void* model;
};

extern "C" {

void FUN_003ce468(Actor* thisx, PlayState* play) {
    Unk3CE468* self = (Unk3CE468*)thisx;
    s32 i;

    Collider_DestroyCylinder(play, &self->collider);
    func_0048E654(&self->model);
    for (i = 0; i < 4; i++) {
        FUN_00208e4c(&self->parts[i].model);
    }
}
}
