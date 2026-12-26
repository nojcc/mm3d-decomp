/* RVCT 4.1 b1049 matched TU. */
/* FUN_005d1148 (0x5D1148; include/sound/unk_63b344.h): takes the first entry off the list of those of kind 2. Written
 * from the game's code. */
#include "sound/unk_63b344.h"

extern "C" Unk5D1114Entry* FUN_005d1148(Unk5D1114* owner) {
    typedef SoundList<Unk5D1114Entry, 0x1C>::Iterator Iterator;

    if (owner->unk_18.count == 0) {
        return NULL;
    }

    Unk5D1114Entry* entry = Iterator(owner->unk_18.head.next).Get();

    owner->unk_18.Erase(owner->unk_18.Begin());
    return entry;
}
