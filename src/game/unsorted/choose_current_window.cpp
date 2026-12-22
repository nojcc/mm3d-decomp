/* armcc 5.04 b82 matched TU. */
/* FUN_005b07fc (0x5B07FC): makes an item the current window if it may be chosen now. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

struct Unk5B07FCItem {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10(s32 a);

    /* 0x004 */ char unk_004[8];
    /* 0x00C */ void* unk_00C;
    /* 0x010 */ char unk_010[0x17C];
    /* 0x18C */ u8 unk_18C;
}; // size = 0x190

struct Unk5B07FC {
    /* 0x000 */ char unk_000[0x10];
    /* 0x010 */ u8 unk_010;
    /* 0x011 */ char unk_011[0x6A3];
    /* 0x6B4 */ f32 unk_6B4;
    /* 0x6B8 */ f32 unk_6B8;
    /* 0x6BC */ char unk_6BC[8];
    /* 0x6C4 */ u8 unk_6C4;
    /* 0x6C5 */ char unk_6C5[0x13];
    /* 0x6D8 */ Unk5B07FCItem* unk_6D8;
    /* 0x6DC */ Unk5B07FCItem* unk_6DC;
    /* 0x6E0 */ Unk5B07FCItem* unk_6E0;
    /* 0x6E4 */ Unk5B07FCItem* unk_6E4;
    /* 0x6E8 */ Unk5B07FCItem* unk_6E8;
    /* 0x6EC */ Unk5B07FCItem* unk_6EC;
    /* 0x6F0 */ char unk_6F0[0x1C];
    /* 0x70C */ void* unk_70C;
    /* 0x710 */ char unk_710[8];
    /* 0x718 */ Unk5B07FCItem* unk_718;
}; // size = 0x71C

struct Unk5B07FCState {
    /* 0x000 */ char unk_000[0x13D];
    /* 0x13D */ u8 unk_13D;
}; // size = 0x13E

struct Unk5B07FCOwner {
    /* 0x000 */ char unk_000[0x16C];
    /* 0x16C */ Unk5B07FCState* unk_16C;
}; // size = 0x170

struct Unk5B07FCContext {
    /* 0x0 */ char unk_000[4];
    /* 0x4 */ Unk5B07FCOwner* unk_004;
}; // size = 0x8

extern "C" {

s32 FUN_005b07fc(Unk5B07FC* self, Unk5B07FCItem* item, Unk5B07FCContext* context, f32 x, f32 y) {
    Unk5B07FCState* state = context->unk_004->unk_16C;
    if (state == NULL || state->unk_13D != 4 || item->unk_18C == 3) {
        return false;
    }
    if (self->unk_6D8 == item || self->unk_6E0 == item || self->unk_6E4 == item || self->unk_6E8 == item) {
        item->v10(2);
    } else if (self->unk_6EC == item) {
        if (!self->unk_010 || self->unk_718->unk_00C == self->unk_70C) {
            return false;
        }
        self->unk_6C4 = 4;
        self->unk_6B4 = x;
        self->unk_6B8 = y;
    } else if (self->unk_6DC == item) {
        return false;
    }
    if (D_00656010 != NULL) {
        ((Unk5B07FCItem*)D_00656010)->v10(0);
    }
    D_00656010 = item;
    return true;
}
}
