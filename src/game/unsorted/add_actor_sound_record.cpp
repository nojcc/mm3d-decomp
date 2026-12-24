/* armcc 5.04 b82 matched TU. */
/* FUN_00231fdc (0x231FDC): adds the actor's sound to the list. Written from the game's code. */
#include "global.h"

struct Unk231FDC {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual s32 v9();
    virtual void v10();
    virtual s32 v11();
    char x[0x78];
    u8 unk_7C;
};
struct Unk229128;
typedef struct Unk231FDCP {
    /* 0x0000 */ char unk_0000[0x8D28];
    /* 0x8D28 */ char unk_8D28[4];
} Unk231FDCP;

extern "C" {

void FUN_00231fdc(Unk231FDC* self, Unk231FDCP* play, f32 d) {
    Unk229128* rec = (Unk229128*)FUN_00232168(play->unk_8D28, self);
    s32 c = self->v11();

    FUN_00229128(rec, self->unk_7C, self->v9(), c, d);
}
}
