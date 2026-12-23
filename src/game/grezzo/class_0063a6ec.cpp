/* armcc 5.04 b82 matched TU. */
/* _ZN9Unk63A6ECC1Ev (0x5BE378): the constructor of the class at vtable 0x63A6EC. Written from the game's code. */
#include "global.h"

struct Unk63A6EC {
    Unk63A6EC();
    virtual ~Unk63A6EC();

    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
};

Unk63A6EC::Unk63A6EC() : unk_08(0), unk_0C(1.0f), unk_10(0.0f) {
}
