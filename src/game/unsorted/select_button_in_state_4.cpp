/* armcc 5.04 b82 matched TU. */
/* FUN_00615728 (0x615728): makes a button the current one when it can be pressed: gives it the state 2 and the one
 * before it the state 0; returns whether it did. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

typedef struct Unk615728Player {
    /* 0x000 */ char unk_000[0x13D];
    /* 0x13D */ u8 unk_13D;
} Unk615728Player;

typedef struct Unk615728EventSub {
    /* 0x000 */ char unk_000[0x16C];
    /* 0x16C */ Unk615728Player* unk_16C;
} Unk615728EventSub;

typedef struct Unk615728Event {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk615728EventSub* unk_4;
} Unk615728Event;

class Unk615728Button {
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

typedef struct Unk615728 {
    /* 0x000 */ char unk_000[0x4];
    /* 0x004 */ char base[0x78C];
    /* 0x790 */ u8 unk_790;

    s32 OnPress(Unk615728Button* button, Unk615728Event* event) {
        Unk615728Player* player = event->unk_4->unk_16C;

        if (player != NULL && player->unk_13D == 4 && button->unk_18C != 3) {
            button->SetState(2);
            if (D_00656010 != NULL) {
                ((Unk615728Button*)D_00656010)->SetState(0);
            }
            D_00656010 = button;
            unk_790 = 1;
            return true;
        }
        return false;
    }
} Unk615728;

extern "C" {

s32 FUN_00615728(char* base, Unk615728Button* button, Unk615728Event* event) {
    return ((Unk615728*)(base - 4))->OnPress(button, event);
}
}
