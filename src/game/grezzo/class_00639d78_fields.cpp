/* armcc 5.04 b82 matched TU. */
/* Unk639D78's one-instruction members (include/grezzo/class_00639d78.h). The game has no copy of any: armlink's
 * --inline put each one's instruction at every call and --remove then dropped them (symbols/removed.csv). They are in a
 * file of their own so that armcc calls them. No assert string names the file, so the name is a placeholder. No
 * zeldaret counterpart. */
#include "grezzo/class_00639d78.h"

SdkResult Unk639D78::GetResult() {
    return result;
}

u32 Unk639D78::GetSize() {
    return size;
}

void* Unk639D78::GetData() {
    return data;
}

void Unk639D78::SetUnk0C(u32 value) {
    unk_0C = value;
}

void Unk639D78::SetUnk1B(u8 value) {
    unk_1B = value;
}
