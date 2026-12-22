/* armcc 5.04 b82 matched TU. */
/* FUN_0037a338 (0x37A338): updates the animation and plays a sound every 100 to 150 frames. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk37A338 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0xA];
    /* 0x28E */ s16 timer;
} Unk37A338;

extern "C" {

void FUN_0037a338(Unk37A338* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (DECR(self->timer) == 0) {
        self->timer = FUN_001f7488(100, 50);
        Actor_PlaySfx(&self->actor, 0x1000557);
    }
}
}
