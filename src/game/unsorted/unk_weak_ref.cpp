/* armcc 5.04 b82 matched TU. */
/* UnkWeakRef (include/unk_weak_ref.h): its destructor. Written from the game's code: no zeldaret counterpart. No assert
 * string names the file, so the name is a placeholder. The destructor tests obj again after it clears the target's
 * reference, as the game does: the store through obj may change obj, so the test is not folded. */
#include "global.h"
#include "unk_weak_ref.h"

UnkWeakRef::~UnkWeakRef() {
    if (obj != NULL) {
        if (obj->unk_114 == this) {
            obj->unk_114 = NULL;
        }
        if (obj != NULL) {
            obj = NULL;
        }
    }
}
