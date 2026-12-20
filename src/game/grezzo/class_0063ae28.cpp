/* armcc 5.04 b82 matched TU. */
/* The file at vtable 0x63AE28 (include/grezzo/class_0063ae28.h): the slots that pass straight to the handle's
 * client. No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret
 * counterpart. */
#include "grezzo/class_0063ae28.h"

#ifdef NON_MATCHING
// Registers only: the game keeps offset's low word in r5 and its high word in r4 across GetHandle; armcc the other
// way round. SetSize the same.
s32 Unk63AE28::Read(s32* readSize, s64 offset, void* buffer, u32 size) {
    Unk63AE28Client client(GetHandle());
    return client.Read(readSize, offset, buffer, size);
}

s32 Unk63AE28::SetSize(s64 size) {
    Unk63AE28Client client(GetHandle());
    return client.SetSize(size);
}
#endif

s32 Unk63AE28::SetPriority(u32 priority) {
    Unk63AE28Client client(GetHandle());
    return client.SetPriority(priority);
}

s32 Unk63AE28::OpenLinkFile(u32* linkHandle) {
    Unk63AE28Client client(GetHandle());
    return client.OpenLinkFile(linkHandle);
}
