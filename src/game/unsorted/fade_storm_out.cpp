/* armcc 5.04 b82 matched TU. */
/* func_8096B1FC (0x27070C): fades the storm out every sixth frame, then ends it. Written from the game's code. */
#include "global.h"

typedef struct Unk27070C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x2];
    /* 0x1FA */ u8 unk_1FA;
} Unk27070C;

extern "C" {

void func_8096B1FC(Unk27070C* self, PlayState* play) {

    if (play->unk_883E != 0) {
        if (play->frames % 6 == 0) {
            play->unk_883E--;
            if (play->unk_883E == 8) {
                FUN_001736ac(play);
            }
        }
    } else {
        FUN_0017e63c(self->unk_1FA);
        Actor_Kill(&self->actor);
    }
}
}
