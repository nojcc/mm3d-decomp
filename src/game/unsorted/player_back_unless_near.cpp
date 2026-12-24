/* armcc 5.04 b82 matched TU. */
/* FUN_0023ffec (0x23FFEC): hides, unless the player is near. Written from the game's code. */
#include "global.h"

struct V23FFECv {
    char x[32];
    s32 (*f)(void* p, PlayState* play);
};
typedef struct Unk23FFEC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x13C];
    /* 0x334 */ V23FFECv* v;
} Unk23FFEC;

extern "C" {

extern u16 D_0068DFEA[];
s32 FUN_001dde28(PlayState* p, Unk23FFEC* s, u16* a, s32 b);
void FUN_0023fe44(Unk23FFEC* s, PlayState* p);

void FUN_0023ffec(Unk23FFEC* self, PlayState* play) {
    s32 done = self->v->f(&self->v, play);

    if (FUN_001dde28(play, self, D_0068DFEA, 1) == 0 && done != 0) {
        FUN_0023fe44(self, play);
    }
}
}
