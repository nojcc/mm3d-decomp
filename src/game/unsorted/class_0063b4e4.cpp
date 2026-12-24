/* armcc 5.04 b82 matched TU. */
/* FUN_001b5740 (0x1B5740): the constructor of the class whose vtable address point is 0x63B4E4, which its destructor
 * (0x5D5EAC) also stores. No assert string names the class. Written from the game's code. */
#include "global.h"

struct Unk63B4E4 {
    Unk63B4E4();             // 0x1B5740
    virtual void vfunc_00(); // [0] 0x5D5EAC

    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ OsLightEvent event;
    /* 0x14 */ u8 unk_14;
    /* 0x18 */ s32 unk_18;
};

Unk63B4E4::Unk63B4E4() {
    unk_04 = 0;
    unk_08 = 0;
    event.state = 0;
    event.lock = 0;
    FUN_0017a7f8(&event, true);
    unk_14 = 0;
    unk_18 = 0;
    FUN_0017a900(&event);
}
