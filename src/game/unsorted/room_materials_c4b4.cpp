/* armcc 5.04 b82 matched TU. */
/* FUN_00170450 (0x170450): gives the object at +0xC4B4 of the play state to the material of each model of the two
 * rooms (FUN_0021a184). The loop is in the game twice, once for each room (0x170464, 0x1704BC). Written from the game's
 * code: no zeldaret counterpart. */
#include "global.h"
#include "unk_1f5998.h"

static inline void Room_SetUnkC4B4(Unk1F5998* room, void* unkC4B4) {
    for (u8 i = 0; i < room->count; i++) {
        if (room->entries[i].target != NULL) {
            ModelMaterial* material = FUN_001f26c8(room->entries[i].target);

            if (material != NULL) {
                FUN_0021a184(unkC4B4, material);
            }
        }
    }
}

extern "C" {

void FUN_00170450(PlayState* play) {
    Room_SetUnkC4B4((Unk1F5998*)&play->roomNum, play->unk_C4B4);
    Room_SetUnkC4B4((Unk1F5998*)&play->prevRoomNum, play->unk_C4B4);
}
}
