/* armcc 5.04 b82 matched TU. */
/* FUN_0046d2b8 (0x46D2B8): starts the actor's cutscene and, when it starts, sets the message window's mode to 1 and the
 * action to FUN_002564c4. Written from the game's code. */
#include "global.h"

typedef struct Unk46D2B8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ void (*actionFunc)(struct Unk46D2B8* self, PlayState* play);
} Unk46D2B8;

extern "C" {

void FUN_002564c4(Unk46D2B8* self, PlayState* play); // 0x2564C4

void FUN_0046d2b8(Unk46D2B8* self) {
    if (SubS_StartCutscene(&self->actor, 0, -1, 0)) {
        FUN_001d17fc(MessageMgr_Get()->window, 1);
        self->actionFunc = FUN_002564c4;
    }
}
}
