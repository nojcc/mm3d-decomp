/* armcc 5.04 b82 matched TU. */
/* FUN_0017d788 (0x17D788): runs three slots for each of its parts. Written from the game's code. */
#include "global.h"

class Unk17D788 {
  public:
    virtual void v0(s32 i);
    virtual void v1(s32 i);
    virtual void v2(s32 i);
    char p[0x10];
    u8 count;
};

extern "C" {

void FUN_0017d788(Unk17D788* self) {
    u32 i;

    for (i = 0; i < self->count; i++) {
        self->v0(i);
        self->v1(i);
        self->v2(i);
    }
}
}
