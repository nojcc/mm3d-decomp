/* armcc 5.04 b82 matched TU. */
/* FUN_004be9a0 (0x4BE9A0): frees its collider and models. Written from the game's code. */
#include "global.h"

struct Unk4BE9A0 { /* 0x000 */
    Actor actor;
    ColliderCylinder collider;
    char p[0x3EC - 0x1F8 - sizeof(ColliderCylinder)];
    void* unk_3EC;
    void* unk_3F0[10];
    void* unk_418;
    void* unk_41C;
    void* unk_420[10];
};

extern "C" {

void FUN_004be9a0(Unk4BE9A0* self, PlayState* play) {
    s32 i;

    Collider_DestroyCylinder(play, &self->collider);
    func_0048E654(&self->unk_3EC);
    for (i = 0; i < 10; i++) {
        func_0048E654(&self->unk_3F0[i]);
    }
    func_0048E654(&self->unk_418);
    func_0048E654(&self->unk_41C);
    for (i = 0; i < 10; i++) {
        func_0048E654(&self->unk_420[i]);
    }
}
}
