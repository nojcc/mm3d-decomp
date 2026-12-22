/* armcc 5.04 b82 matched TU. */
/* FUN_0043875c (0x43875C): kills the actor when the week event flag its params name is set, else runs its function at
 * +0x1F8. Written from the game's code. */
#include "global.h"

struct Unk43875C;

typedef void (*Unk43875CFunc)(struct Unk43875C* self, PlayState* play);

typedef struct Unk43875C {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ Unk43875CFunc actionFunc;
} Unk43875C;

extern "C" {

void FUN_0043875c(Unk43875C* self, PlayState* play) {
    if (CHECK_WEEKEVENTREG((u16)self->actor.params)) {
        Actor_Kill(&self->actor);
    } else {
        self->actionFunc(self, play);
    }
}
}
