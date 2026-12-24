/* armcc 5.04 b82 matched TU. */
/* FUN_00506804 (0x506804): removes its actor when it has no parent or the play state's unk_10FC4 is 0, else updates
 * the skeleton and keeps whether the animation ended. Written from the game's code. */
#include "global.h"

typedef struct Unk506804 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0xC18];
    /* 0xEA0 */ u8 animDone;
} Unk506804;

extern "C" {

void FUN_00506804(Actor* thisx, PlayState* play) {
    Unk506804* self = (Unk506804*)thisx;

    if ((play->unk_10FC4 == 0) || (thisx->parent == NULL)) {
        Actor_Kill(thisx);
    } else {
        self->animDone = FUN_004cfab0(&self->skelAnime);
    }
}
}
