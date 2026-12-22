/* armcc 5.04 b82 matched TU. */
/* FUN_00477df0 (0x477DF0): counts the halfword at +0x6C0 of its parent down to 0 while the parent is updating, then
 * frees the skeleton at +0x1F8. Written from the game's code. */
#include "global.h"

typedef struct Unk477DF0Parent {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4C8];
    /* 0x6C0 */ s16 unk_6C0;
} Unk477DF0Parent;

typedef struct Unk477DF0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
} Unk477DF0;

extern "C" {

void FUN_00477df0(Unk477DF0* self) {
    if (self->actor.parent != NULL && self->actor.parent->update != NULL) {
        Unk477DF0Parent* parent = (Unk477DF0Parent*)self->actor.parent;

        if (parent->unk_6C0 > 0) {
            parent->unk_6C0--;
        }
    }
    FUN_001fd148(&self->skelAnime);
}
}
