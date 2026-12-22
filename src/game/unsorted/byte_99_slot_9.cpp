/* armcc 5.04 b82 matched TU. */
/* FUN_005d4178 (0x5D4178): stores its argument in the byte at +0x99, hands itself to FUN_00155050 with the object at
 * +0x10 when there is one, and calls its slot 9. Written from the game's code. */
#include "global.h"

class Unk5D4178 {
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();

    /* 0x04 */ char unk_04[0xC];
    /* 0x10 */ void* unk_10;
    /* 0x14 */ char unk_14[0x85];
    /* 0x99 */ u8 unk_99;
};

extern "C" {

void FUN_00155050(void* p, Unk5D4178* obj); // 0x155050

void FUN_005d4178(Unk5D4178* self, u8 value) {
    self->unk_99 = value;
    if (self->unk_10 != NULL) {
        FUN_00155050(self->unk_10, self);
    }
    self->Slot9();
}
}
