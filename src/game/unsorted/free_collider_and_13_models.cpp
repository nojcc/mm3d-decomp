/* armcc 5.04 b82 matched TU. */
/* FUN_003d1270 (0x3D1270): frees its collider and models. Written from the game's code. */
#include "global.h"

struct Unk3D1270 {
    /* 0x000 */ Actor actor;
    char unk_1F8[0x8];
    u8 unk_200;
    char unk_201[0x57];
    ColliderCylinder collider;
    void* unk_2B0;
    void* unk_2B4;
    void* unk_2B8[11];
};

extern "C" {

void FUN_003d1270(Unk3D1270* self, PlayState* play) {
    s32 i;

    if (self->unk_200 == 0) {
        Collider_DestroyCylinder(play, &self->collider);
    }
    func_0048E654(&self->unk_2B4);
    for (i = 0; i < 11; i++) {
        func_0048E654(&self->unk_2B8[i]);
    }
    FUN_00208e4c(&self->unk_2B0);
}
}
