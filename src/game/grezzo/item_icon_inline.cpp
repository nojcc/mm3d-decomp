/* armcc 5.04 b82 matched TU. */
/* ItemIcon_GetCount, one instruction: the game has no copy of it, as armlink's --inline put the load at the call in
 * Unk63A748's update (0x5BF800) and --remove then dropped it (symbols/removed.csv). It is in a file of its own so that
 * armcc calls it. No assert string names the file, so the name is a placeholder. No zeldaret counterpart. */
#include "global.h"

extern "C" s32 ItemIcon_GetCount(ItemIcon* self) {
    return self->number;
}
