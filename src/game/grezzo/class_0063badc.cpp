/* armcc 5.04 b82 matched TU. */
/* The constructor of the texture object (include/grezzo/class_0063badc.h). No assert string names the file.
 * D_006A3A48.unk_04 is a word in include/variables.h, so its getter's result is cast to the object it points to, as in
 * class_0063ba7c.cpp. */
#include "grezzo/class_0063badc.h"

Unk63BADC::Unk63BADC() {
    unk_4C = 0;
    unk_54 = 0;
    memset(header, 0, sizeof(header));
    unk_50 = ((Unk1D6F7C*)FUN_001d6f7c())->unk_190;
}
