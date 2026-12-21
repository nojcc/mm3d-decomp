/* armcc 5.04 b82 matched TU. */
/* FUN_001b4e50: undoes a link to an Unk63B2AC (include/grezzo/class_0063b2ac.h): the owner's pointer back to it at
 * 0x2AF4 is cleared when it is this link, then the link's owner, tested again as in UnkWeakRef's destructor. Its own
 * unit, as class_0063b2ac_3.cpp calls it out of line. No assert string names the file. */
#include "global.h"
#include "grezzo/class_0063b2ac.h"

// A link to an Unk63B2AC, which keeps a pointer back to it at 0x2AF4.
struct Unk63B2ACLink {
    /* 0x00 */ Unk63B2AC* owner;
};

extern "C" void FUN_001b4e50(void* link) {
    Unk63B2ACLink* self = (Unk63B2ACLink*)link;

    if (self->owner != NULL) {
        self->owner->linkHolder.Release(self);
        if (self->owner != NULL) {
            self->owner = NULL;
        }
    }
}
