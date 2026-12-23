/* armcc 5.04 b82 matched TU. */
/* FUN_00402f54 (0x402F54): updates its parts or frees their models. Written from the game's code. */
#include "global.h"

class Unk402F54Part {
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    char p[0x5C];
};
struct Unk402F54 { /* 0x000 */
    Actor actor;
    char p0[1];
    u8 unk_1F9;
    char p[0x1580 - 0x1FA];
    char parts[20][0x60];
    void* models[20];
};

extern "C" {

void FUN_00402f54(Actor* thisx, PlayState* play) {
    Unk402F54* self = (Unk402F54*)thisx;
    s32 i;

    if (self->unk_1F9) {
        for (i = 0; i < thisx->params; i++) {
            ((Unk402F54Part*)self->parts[i])->v6();
        }
    } else {
        for (i = 0; i < thisx->params; i++) {
            func_0048E654(&self->models[i]);
        }
    }
}
}
