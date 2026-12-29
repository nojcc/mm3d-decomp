/* armcc 5.04 b82 matched TU. */
/* OcarinaMgrUnk00::FUN_00155014 (include/z3Docarina.h), in its own unit: OcarinaMgr's destructor calls it out of line.
 * Written from the game's code. It tests owner again after it clears the owner's pointers, as the game does: the
 * stores through owner may change owner, so the test is not folded. No assert string names the file. */
#include "global.h"
#include "sound/player.h"

void OcarinaMgrUnk00::FUN_00155014(void) {
    if (owner != NULL) {
        if (owner->unk_08.handle == this) {
            owner->unk_08.handle = NULL;
        }
        if (owner->unk_0C.handle == this) {
            owner->unk_0C.handle = NULL;
        }
        if (owner != NULL) {
            owner = NULL;
        }
    }
}
