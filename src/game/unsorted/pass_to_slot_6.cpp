/* armcc 5.04 b82 matched TU. */
/* FUN_005dfddc (0x5DFDDC): passes a matrix to slot 6 of each of its objects. Written from the game's code. */
#include "global.h"

class Unk5DFDDCItem {
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(MtxF* mtx);
};
struct Unk5DFDDC {
    s32 unk_00;
    u32 count;
    Unk5DFDDCItem** items;
};

extern "C" {

s32 FUN_005dfddc(Unk5DFDDC* self, MtxF* mtx) {
    u32 i;

    for (i = 0; i < self->count; i++) {
        self->items[i]->v6(mtx);
    }
    return 0;
}
}
