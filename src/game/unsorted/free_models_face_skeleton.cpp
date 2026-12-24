/* armcc 5.04 b82 matched TU. */
/* FUN_0040623c (0x40623C): frees the actor's models, face and skeleton. Written from the game's code. */
#include "global.h"

typedef struct Unk40623C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ char skel[4];
    /* 0x200 */ char unk_200[0x2F8];
    /* 0x4F8 */ void* unk_4F8;
    /* 0x4FC */ char face[4];
    /* 0x500 */ char unk_500[0x1EC];
    /* 0x6EC */ void* unk_6EC;
} Unk40623C;

extern "C" {

void FUN_0040623c(Unk40623C* self, void* play) {
    if (self->unk_6EC != NULL) {
        FUN_0020b8b8(FUN_001f1398(), self->unk_6EC);
        self->unk_6EC = NULL;
    }
    if (self->unk_4F8 != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), self->unk_4F8);
        self->unk_4F8 = NULL;
    }
    FUN_001fdb54(self->face);
    FUN_001fd148((SkelAnime*)self->skel);
}
}
