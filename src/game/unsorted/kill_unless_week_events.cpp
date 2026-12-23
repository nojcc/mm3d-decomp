/* armcc 5.04 b82 matched TU. */
/* FUN_002f9a14 (0x2F9A14): stops its cutscene and removes itself unless one of three week events is set. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk2F9A14 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ s16 unk_1FC;
    /* 0x1FE */ char unk_1FE[0x2];
    /* 0x200 */ s16 csId;
} Unk2F9A14;

extern "C" {

void FUN_002f9a14(Unk2F9A14* self, PlayState* play) {
    if (self->unk_1FC != 0) {
        if (self->unk_1FC < 15) {
            self->actor.colChkInfo.health = 0;
        }
        return;
    }
    if (!CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(75, 0x40)) &&
        !CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(73, 0x10)) &&
        !CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(85, 0x02))) {
        CutsceneManager_Stop(self->csId);
    }
    Actor_Kill(&self->actor);
}
}
