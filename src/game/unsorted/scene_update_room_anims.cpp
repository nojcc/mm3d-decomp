/* armcc 5.04 b82 matched TU. */
/* Scene_UpdateRoomAnims (0x171C44): updates the animations of the two rooms and runs the scene's function for each,
 * unless the room has none or the update is stopped. Written from the game's code. */
#include "global.h"
#include "unk_69b098.h"

typedef struct Unk171C44Room {
    /* 0x00 */ char unk_00[0x7];
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ char unk_08[0x18];
    /* 0x20 */ char anims[0x44];
} Unk171C44Room; // size = 0x64

static inline void Room_UpdateAnims(PlayState* play, Unk171C44Room* room, s32 isCurrent) {
    if (room->unk_07 != 0 && !(play->unk_0AAC & 1)) {
        AnimPlayerList_Update(room->anims);
    }
    if (room->unk_07 != 0 || play->sceneConfig == 32) {
        D_0069B098[play->sceneConfig].update(play, room, isCurrent);
    }
}

extern "C" {

void Scene_UpdateRoomAnims(PlayState* play) {
    Room_UpdateAnims(play, (Unk171C44Room*)&play->roomNum, true);
    Room_UpdateAnims(play, (Unk171C44Room*)&play->prevRoomNum, false);
}
}
