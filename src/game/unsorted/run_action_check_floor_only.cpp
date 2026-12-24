/* armcc 5.04 b82 matched TU. */
/* FUN_004ec86c (0x4EC86C): runs its action and checks the floor with no wall or ceiling distance. Written from the
 * game's code. */
#include "global.h"

struct Unk4EC86C;

typedef void (*Unk4EC86CActionFunc)(struct Unk4EC86C* self, PlayState* play);

typedef struct Unk4EC86C {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ Unk4EC86CActionFunc actionFunc;
} Unk4EC86C;

extern "C" {

void FUN_004ec86c(Actor* thisx, PlayState* play2) {
    Unk4EC86C* self = (Unk4EC86C*)thisx;
    PlayState* play = play2;

    self->actionFunc(self, play);
    Actor_UpdateBgCheckInfo(play, &self->dyna.actor, 0.0f, 0.0f, 0.0f, 4);
}
}
