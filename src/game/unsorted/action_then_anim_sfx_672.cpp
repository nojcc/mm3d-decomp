/* armcc 5.04 b82 matched TU. */
/* FUN_00510c84 (0x510C84): runs the function at +0xEFC and, while it still updates, steps the skeleton, keeps its
 * result at +0xEA0 and plays sound 0x1000672. Written from the game's code. */
#include "global.h"

typedef struct Unk510C84 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0xC18];
    /* 0xEA0 */ u8 animDone;
    /* 0xEA1 */ char unk_EA1[0x5B];
    /* 0xEFC */ void (*actionFunc)(struct Unk510C84* self, PlayState* play);
} Unk510C84;

extern "C" {

void FUN_00510c84(Unk510C84* self, PlayState* play) {
    self->actionFunc(self, play);
    if (self->actor.update != NULL) {
        self->animDone = FUN_004cfab0(&self->skelAnime);
        Actor_PlaySfx_Flagged(&self->actor, 0x1000672);
    }
}
}
