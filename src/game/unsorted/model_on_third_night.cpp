/* armcc 5.04 b82 matched TU. */
/* FUN_00408eac (0x408EAC): makes its model, and is there only at night, or the third day only without a week event.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk408EAC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ Model* model;
} Unk408EAC;

extern "C" {

void FUN_00408eac(Actor* thisx, PlayState* play) {
    Unk408EAC* self = (Unk408EAC*)thisx;

    if (gCommonData.save.isNight != 1 ||
        (gCommonData.save.day % 5 == 3 && CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(22, 0x01)))) {
        Actor_Kill(thisx);
    }
    FUN_001f4fec(thisx, play, &self->model, 0, NULL);
    Actor_SetScale(thisx, 0.1f);
}
}
