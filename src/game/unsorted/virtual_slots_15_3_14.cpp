/* armcc 5.04 b82 matched TU. */
/* FUN_0023d4e0 (0x23D4E0): calls slots 15, 3 and 14 of the object at +8. Written from the game's code. */
#include "global.h"

class Unk23D4E0Obj {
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
};

typedef struct Unk23D4E0 {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ Unk23D4E0Obj* obj;
} Unk23D4E0;

extern "C" {

void FUN_0023d4e0(Unk23D4E0* self) {
    self->obj->Slot15();
    self->obj->Slot3();
    self->obj->Slot14();
}
}
