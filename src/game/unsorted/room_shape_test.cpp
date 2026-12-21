/* FUN_001b2c0c (0x1B2C0C): false when PlayState's pointer at +0xC26C is NULL, else whether the byte it points to is
 * not 1 (perhaps the room's shape type, mm's ROOM_SHAPE_TYPE_IMAGE being 1); callers 0x18BB78, 0x18E35C and
 * 0x44A7D4. Written from the game's code: no zeldaret function has this body. */
#include "global.h"

extern "C" bool FUN_001b2c0c(PlayState* play) {
    if (play->unk_C26C == NULL) {
        return false;
    }
    return *play->unk_C26C != 1;
}
