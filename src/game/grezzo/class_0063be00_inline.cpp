/* armcc 5.04 b82 matched TU. */
/* The one-instruction members that Unk63BE00's slots 21 and 27 call (include/grezzo/class_0063be00.h and
 * combiner_stages.h). The game has no copy of them: armlink's --inline put the instruction, or a NOP for the empty
 * ones, at every call and --remove then dropped them (symbols/removed.csv). They are in a file of their own so that
 * armcc calls them. No assert string names the file, so the name is a placeholder. No zeldaret counterpart. */
#include "grezzo/class_0063be00.h"
#include "grezzo/combiner_stages.h"

Unk157364::Unk157364() {
}

Unk157364::~Unk157364() {
}

Unk167970::~Unk167970() {
}

void Unk167970::SetUnk04(u8 value) {
    unk_04 = value;
}
