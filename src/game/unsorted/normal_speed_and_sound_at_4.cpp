/* armcc 5.04 b82 matched TU. */
/* FUN_0056ba5c (0x56BA5C): updates the skeleton at normal speed, and plays a sound at the frame 4. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk56BA5C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xA8];
    /* 0x2A0 */ SkelAnime skelAnime;
} Unk56BA5C;

extern "C" {

void FUN_0056ba5c(Unk56BA5C* self, PlayState* play) {
    self->skelAnime.unk_3C.playSpeed = 1.0f;
    SkelAnime_Update(&self->skelAnime);
    if (FUN_0022dc60(&self->skelAnime, 4.0f, 2.0f / 3.0f)) {
        Actor_PlaySfx(&self->actor, 0x10004A9);
    }
}
}
