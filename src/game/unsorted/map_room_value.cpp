/* FUN_004e47dc (0x4E47DC): stores a value in the halfword at +4 of room index of the map data's rooms
 * (D_006890F4.rooms, docs/hud.md) when they exist and the index is below their count; the first argument is not read
 * (callers 0x263244 and 0x3F13C0). Written from the game's code: no zeldaret counterpart. */
#include "global.h"

extern "C" void FUN_004e47dc(void* self, u16 room, s16 value) {
    if ((D_006890F4.rooms != NULL) && (room < D_006890F4.roomCount)) {
        D_006890F4.rooms[room].unk_4 = value;
    }
}
