/* armcc 5.04 b82 matched TU. */
/* The one-instruction members that Unk63BBB4's slot 26 (0x5E373C), Unk63BCE4's slot 23 (0x5EA250) and the writers in
 * gpu_state_writers.cpp call (include/grezzo/class_0063bbb4.h). The game has no copy of them: armlink's --inline put
 * the instruction, or a NOP for the one that returns its object, at every call and --remove then dropped them
 * (symbols/removed.csv). They are in a file of their own so that armcc calls them. No assert string names the file, so
 * the name is a placeholder. No zeldaret counterpart. */
#include "grezzo/class_0063bbb4.h"
#include "grezzo/class_0063bce4.h"

s8 Unk5E373CState::GetUnk04() const {
    return unk_4;
}

void Unk5E373CState::SetUnk04(s8 value) {
    unk_4 = value;
}

s8 Unk610810::GetUnk04() const {
    return unk_4;
}

Unk5E373CState* Unk5E373CEntry::GetState() {
    return &state;
}

Unk610810* Unk5E373CEntry::GetUnk10() {
    return &unk_10;
}

const Unk5E6C30* Unk5E6C30::GetState() const {
    return this;
}

const Unk109108* Unk109108::GetState() const {
    return this;
}
