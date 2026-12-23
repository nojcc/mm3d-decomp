/* armcc 5.04 b82 matched TU. */
/* FUN_003cbce4 (0x3CBCE4): frees its collider and models. Written from the game's code. */
#include "global.h"

struct Unk3CBCE4 {
    /* 0x000 */ Actor actor;
    char unk_1F8[0x14];
    ColliderCylinder collider;
    char unk_pad[0x674 - 0x20C - sizeof(ColliderCylinder)];
    void* unk_674;
    void* unk_678;
    void* unk_67C[20];
};

extern "C" {

void FUN_003cbce4(Actor* thisx, PlayState* play) {
    Unk3CBCE4* self = (Unk3CBCE4*)thisx;
    s32 i;

    Collider_DestroyCylinder(play, &self->collider);
    func_0048E654(&self->unk_674);
    func_0048E654(&self->unk_678);
    for (i = 0; i < 20; i++) {
        FUN_00208e4c(&self->unk_67C[i]);
    }
}
}
