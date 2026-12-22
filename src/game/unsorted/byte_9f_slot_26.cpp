/* armcc 5.04 b82 matched TU. */
/* FUN_005bfd68 (0x5BFD68): when its third argument differs from the byte at +0x9F, calls its slot 26 with its second
 * argument, the old byte, the new one and its fourth argument, and stores the new one. Written from the game's code. */
#include "global.h"

class Unk5BFD68 {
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26(void* a, u8 prev, u8 next, void* b);

    /* 0x04 */ char unk_04[0x9B];
    /* 0x9F */ u8 unk_9F;
};

extern "C" {

void FUN_005bfd68(Unk5BFD68* self, void* a, u8 value, void* b) {
    if (self->unk_9F != value) {
        self->Slot26(a, self->unk_9F, value, b);
        self->unk_9F = value;
    }
}
}
