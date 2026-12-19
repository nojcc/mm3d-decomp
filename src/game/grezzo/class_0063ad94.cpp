/* armcc 5.04 b82 matched TU. */
/* The stream at vtable 0x63AD94 (include/grezzo/class_0063ad94.h): its slot 3, among the leaf functions armlink moved
 * to the end of .text. No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No
 * zeldaret counterpart. */
#include "grezzo/class_0063ad94.h"

s32 Unk63AD94::GetSize(s64* size) {
    *size = end - start;
    return 0;
}
