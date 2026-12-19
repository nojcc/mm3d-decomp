/* armcc 5.04 b82 matched TU. */
/* Unk63BBB4's slot 7 (include/grezzo/class_0063bbb4.h), which armlink placed apart from its other slots. No assert
 * string names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063bbb4.h"

s8 Unk63BBB4::FUN_006106fc(s32 index) {
    if (index >= jointCount) {
        return false;
    }
    return jointShown[index];
}
