/* armcc 5.04 b82 matched TU. */
/* The constructor of the texture object (include/grezzo/class_0063badc.h) and its slot 2. No assert string names the
 * file. */
#include "grezzo/class_0063badc.h"

Unk63BADC::Unk63BADC() {
    unk_4C = 0;
    unk_54 = 0;
    memset(header, 0, sizeof(header));
    unk_50 = FUN_001d6f7c()->unk_190;
}

bool Unk63BADC::vfunc_08() {
    return unk_4C != 0;
}
