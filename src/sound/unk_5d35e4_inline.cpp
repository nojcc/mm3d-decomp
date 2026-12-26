/* RVCT 4.1 b1049 matched TU. */
/* The empty constructor and destructor of the local in Unk63B224's slot 2 (0x5D35E4; include/sound/unk_63b238.h). The
 * game has no copy of them: armlink's --inline put a NOP at both calls (symbols/removed.csv). They are in a file of
 * their own so that armcc calls them. */
#include "sound/unk_63b238.h"

Unk5D35E4Local::Unk5D35E4Local() {
}

Unk5D35E4Local::~Unk5D35E4Local() {
}
