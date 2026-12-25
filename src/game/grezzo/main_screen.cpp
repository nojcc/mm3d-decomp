/* armcc 5.04 b82 matched TU. */
/* The main screen (MainScreen_Draw, 0x59B3EC, is its slot 9; its vtable's slots 7 on are at 0x639E80). No assert
 * string names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. Its struct
 * is not written yet, so self is void*. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"
#include "grezzo/unk_00729000.h"

void FUN_0059b4f8(void* self, UiScreenContext* context) {
    PlayState* play = context->owner->gameState;

    if (play != NULL && play->unk_13D == 4) {
        play->unk_0AAC = 3;
        play->unk_CCAC = false;
    }
    FUN_0010845c(&D_00729000, 0);
}
