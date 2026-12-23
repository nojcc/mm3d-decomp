/* armcc 5.04 b82 matched TU. */
/* FUN_00425220 (0x425220): removes its floor and collider and frees its models. Written from the game's code. */
#include "global.h"

struct Unk425220 { /* 0x000 */
    DynaPolyActor dyna;
    char unk_20C[0x14];
    ColliderJntSph collider;
    char p[0x6A0 - 0x220 - sizeof(ColliderJntSph)];
    void* unk_6A0;
    void* unk_6A4;
    void* unk_6A8[20];
};

extern "C" {

void FUN_00425220(Unk425220* self, PlayState* play) {
    s32 i;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    Collider_DestroyJntSph(play, &self->collider);
    func_0048E654(&self->unk_6A0);
    func_0048E654(&self->unk_6A4);
    for (i = 0; i < 20; i++) {
        FUN_00208e4c(&self->unk_6A8[i]);
    }
}
}
