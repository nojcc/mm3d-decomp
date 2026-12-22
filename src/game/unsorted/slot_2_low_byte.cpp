/* armcc 5.04 b82 matched TU. */
/* FUN_00165438 (0x165438): calls its slot 2 with its first two arguments, 0 and its third, and returns the low byte.
 * Written from the game's code. */
#include "global.h"

class Unk165438 {
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual u32 Slot2(void* a, void* b, s32 c, void* d);
};

extern "C" {

u8 FUN_00165438(Unk165438* self, void* a, void* b, void* c) {
    return self->Slot2(a, b, 0, c);
}
}
