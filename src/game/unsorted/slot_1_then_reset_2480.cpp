/* armcc 5.04 b82 matched TU. */
/* FUN_00144b40 (0x144B40): calls its slot 1, FUN_00159808 on +8, and sets the word at +0x2480 to -1. Written from the
 * game's code. */
#include "global.h"

class Unk144B40 {
  public:
    virtual void Slot0();
    virtual void Slot1();

    /* 0x0004 */ char unk_0004[0x4];
    /* 0x0008 */ char unk_0008[0x2478];
    /* 0x2480 */ s32 unk_2480;
};

extern "C" {

void FUN_00159808(char* p); // 0x159808

void FUN_00144b40(Unk144B40* self) {
    self->Slot1();
    FUN_00159808(self->unk_0008);
    self->unk_2480 = -1;
}
}
