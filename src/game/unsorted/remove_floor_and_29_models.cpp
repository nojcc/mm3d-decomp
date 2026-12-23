/* armcc 5.04 b82 matched TU. */
/* FUN_00408e44 (0x408E44): removes its floor and frees its models. Written from the game's code. */
#include "global.h"

struct Unk408E44 { /* 0x000 */
    DynaPolyActor dyna;
    char p[4];
    void* unk_210;
    void* unk_214;
    void* unk_218[7];
    void* unk_234[20];
};

extern "C" {

void FUN_00408e44(Unk408E44* self, PlayState* play) {
    s32 i;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    func_0048E654(&self->unk_210);
    func_0048E654(&self->unk_214);
    for (i = 0; i < 7; i++) {
        func_0048E654(&self->unk_218[i]);
    }
    for (i = 0; i < 20; i++) {
        func_0048E654(&self->unk_234[i]);
    }
}
}
