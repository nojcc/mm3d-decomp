/* armcc 5.04 b82 matched TU. */
/* FUN_0017e958 (0x17E958): shows a message in MessageMgr's layout "Joker.Main.Telop". Its callers pass play first,
 * which it does not read. Written from the game's code. */
#include "grezzo/class_0063c974.h"

extern "C" {
void FUN_0017e958(PlayState* play, s32 textId) {
    FUN_0017e974((Unk63C974*)MessageMgr_Get()->layout, textId);
}
}
