/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_room.c.
 * FUN_0014d638 (0x14D638) is the end of mm's Room_SetupFirstRoom, from the test of the respawn flag, which MM3D makes a
 * function of its own. MM3D's: the room is asked for with a fourth argument of 1 (0x14D6B8), and until that succeeds
 * the game's loop goes on and the thread sleeps (0x14D6D8 to 0x14D6F0). */
#include "global.h"

extern "C" {

void FUN_0014d638(PlayState* play, s8* roomNum) {
    s32 room;

    if ((gCommonData.respawnFlag != 0) && (gCommonData.respawnFlag != -2) && (gCommonData.respawnFlag != -7)) {
        s32 respawnMode;

        if ((gCommonData.respawnFlag == -8) || (gCommonData.respawnFlag == -5) || (gCommonData.respawnFlag == -4) ||
            ((gCommonData.respawnFlag < 0) && (gCommonData.respawnFlag != -1) && (gCommonData.respawnFlag != -6))) {
            respawnMode = RESPAWN_MODE_DOWN;
        } else if (gCommonData.respawnFlag < 0) {
            respawnMode = RESPAWN_MODE_TOP;
        } else {
            respawnMode = gCommonData.respawnFlag - 1;
        }
        room = gCommonData.respawn[respawnMode].room;
    } else {
        room = play->setupEntranceList[play->curSpawn].room;
    }

    while (!Room_RequestNewRoom(play, roomNum, room, 1)) {
        FUN_0014e9d4();
        svcSleepThread(0);
    }
}
}
