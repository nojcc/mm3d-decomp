/* armcc 5.04 b82 matched TU. */
/* FUN_006153c0 (0x6153C0): takes a pressed button as the current one, letting go of the one before; returns whether it
 * did. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

class Unk6153C0Button {
  public:
    virtual void v00() = 0;
    virtual void v04() = 0;
    virtual void v08() = 0;
    virtual void v0C() = 0;
    virtual void v10() = 0;
    virtual void v14() = 0;
    virtual void v18() = 0;
    virtual void v1C() = 0;
    virtual void v20() = 0;
    virtual void v24() = 0;
    virtual void SetState(s32 state) = 0; // +0x28

    /* 0x004 */ char unk_004[0x188];
    /* 0x18C */ u8 unk_18C;
};

extern "C" {

s32 FUN_006153c0(void* self, Unk6153C0Button* button) {
    if (button->unk_18C == 3) {
        return false;
    }
    button->SetState(2);
    if (D_00656010 != NULL) {
        ((Unk6153C0Button*)D_00656010)->SetState(0);
    }
    D_00656010 = button;
    return true;
}
}
