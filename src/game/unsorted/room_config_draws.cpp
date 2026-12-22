/* armcc 5.04 b82 matched TU. */
/* FUN_00171be0 (0x171BE0): runs the draw function of the scene's configuration for the current room and the one before,
 * then draws the current room's models. Written from the game's code. */
#include "global.h"
#include "unk_69b098.h"

extern "C" {

void FUN_00171be0(PlayState* play) {
    D_0069B098[play->sceneConfig].draw(play, &play->roomNum, true);
    D_0069B098[play->sceneConfig].draw(play, &play->prevRoomNum, false);
    FUN_00198784((struct Unk198784*)&play->roomNum, 1);
}
}
