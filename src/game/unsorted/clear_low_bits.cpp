/* armcc 5.04 b82 matched TU. */
/* FUN_005dc840 (0x5DC840): runs its slot 8 and clears the low bit of each of its flags. Written from the game's code.
 */
#include "global.h"

class Unk5DC840 {
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    s32 count;
    s32 unk_08;
    u8* flags;
};

extern "C" {

void FUN_005dc840(Unk5DC840* self) {
    s32 i;

    self->v8();
    i = 0;
    while (i < self->count) {
        self->flags[i] &= ~1;
        i++;
    }
}
}
