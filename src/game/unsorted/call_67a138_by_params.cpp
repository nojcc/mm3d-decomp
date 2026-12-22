/* armcc 5.04 b82 matched TU. */
/* FUN_0045a2fc (0x45A2FC): calls the function the table at 0x67A138 holds for bits 4-7 of the actor's params. Written
 * from the game's code. */
#include "global.h"

typedef void (*Unk45A2FCFunc)(Actor* self, PlayState* play);

extern "C" {

extern Unk45A2FCFunc D_0067A138[];

void FUN_0045a2fc(Actor* self, PlayState* play) {
    D_0067A138[(self->params >> 4) & 0xF](self, play);
}
}
