/* armcc 5.04 b82 matched TU. */
/* FUN_00618230 (0x618230): passes on the value within a day that the object at +0x34 returns, as steps of 1440.
 * Written from the game's code. */
#include "global.h"

struct Unk618230Obj {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void aa();
    virtual void ab();
    virtual void ac();
    virtual void ad();
    virtual void ae();
    virtual void af();
    virtual s32 b0();
};
typedef struct Unk618230 {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ Unk618230Obj* unk_34;
} Unk618230;

extern "C" {

void FUN_00618230(char* base) {
    Unk618230* self = (Unk618230*)(base - 4);

    FUN_00607c18(self, self->unk_34->b0() % 1440);
}
}
