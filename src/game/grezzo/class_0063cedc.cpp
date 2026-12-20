/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63CEDC (include/grezzo/class_0063cedc.h): slots 2 (NON_MATCHING) and 3. The destructor is not
 * defined here, so this file does not emit the vtable. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063cedc.h"

#ifdef NON_MATCHING
// Scheduling only: the game sets up Texture_Load's arguments before it clears unk_60; armcc clears it first.
void Unk63CEDC::vfunc_08(void* arg) {
    vfunc_0C();
    unk_60 = 0;
    Texture_Load(texture, arg);
    loaded = 1;
}
#endif

void Unk63CEDC::vfunc_0C() {
    if (loaded) {
        FUN_001562f0(texture);
    }
}
