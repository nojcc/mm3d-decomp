/* armcc 5.04 b82 matched TU. */
/* The file at vtable 0x63AE28 (include/grezzo/class_0063ae28.h): its slot 3, among the leaf functions armlink moved
 * to the end of .text, so in a unit of its own. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063ae28.h"

s32 Unk63AE28::GetSize(s64* size) {
    Unk63AE28Client client(GetHandle());
    return client.GetSize(size);
}
