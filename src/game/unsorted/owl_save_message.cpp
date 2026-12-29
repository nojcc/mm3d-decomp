/* armcc 5.04 b82 matched TU. */
/* FUN_0048eb2c (0x48EB2C): an action of the actor in include/unk_43fb78.h. Once the save has been written it goes on to
 * message 0xE9B and to the action FUN_004c3cec. Written from the game's code. */
#include "unk_43fb78.h"

extern "C" {

s32 FUN_0048eb2c(Unk43FB78* self, PlayState* play) {
    if (SaveFile_UpdateWrite(&play->saveWriter)) {
        Message_ContinueTextbox(play, 0xE9B);
        self->actionFunc = FUN_004c3cec;
    }
    return true;
}
}
