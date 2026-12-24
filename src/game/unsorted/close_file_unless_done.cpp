/* armcc 5.04 b82 matched TU. */
/* FUN_00159808 (0x159808): closes the file unless its state is already final. Written from the game's code. */
#include "global.h"

struct Unk159808V {
    virtual void v0();
    virtual void v1();
};
typedef struct Unk159808 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u8 state;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ char unk_0C[0x4];
    /* 0x10 */ Unk159808V* unk_10;
} Unk159808;

extern "C" {

void FUN_00159808(Unk159808* self) {
    void* p = FUN_00158ae0();

    if (self->state == 2 || self->state == 3) {
        return;
    }
    if (self->state == 6 || self->state == 7 || self->state == 1) {
        return;
    }
    self->unk_10->v1();
    FUN_00159408(p);
    self->state = 6;
    self->unk_08 = -1;
}
}
