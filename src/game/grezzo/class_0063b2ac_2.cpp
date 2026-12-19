/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63B2AC (include/grezzo/class_0063b2ac.h): its slot 2, among the leaf functions armlink moved
 * to the end of .text, so in a unit of its own. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063b2ac.h"

#ifdef NON_MATCHING
// The game puts the else branch's zero between the add and the load of unk_165; armcc after the load. An if gave the
// same.
s32 Unk63B2AC::FUN_0060bb44() {
    return unk_98 ? unk_165 : 0;
}
#endif
