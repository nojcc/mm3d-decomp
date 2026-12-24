/* armcc 5.04 b82 matched TU. */
/* FUN_00224104 appends a pointer to a list (include/grezzo/class_0063c0c8.h). The append is the inline method of the
 * sub-object at +0x4, which gives the game's base-register writeback. Written from the game's code; no assert string
 * names the file. */
#include "global.h"
#include "grezzo/class_0063c0c8.h"

extern "C" void FUN_00224104(Unk63C0C8* self, void* item) {
    self->list.Add(item);
}
