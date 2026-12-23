/* armcc 5.04 b82 matched TU. */
/* FUN_002a89d8 (0x2A89D8): once its timer runs out, stops the cutscene, closes the message and removes itself. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk2A89D8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xAC8];
    /* 0xCC0 */ s16 timer;
    /* 0xCC2 */ char unk_CC2[0x2A];
    /* 0xCEC */ s16 csId;
} Unk2A89D8;

extern "C" {

void FUN_002a89d8(Unk2A89D8* self, PlayState* play) {
    self->timer--;
    if (self->timer <= 0) {
        CutsceneManager_Stop(self->csId);
        Message_CloseTextbox(play);
        Actor_Kill(&self->actor);
    }
}
}
