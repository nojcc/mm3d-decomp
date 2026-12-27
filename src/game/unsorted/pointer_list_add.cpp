/* armcc 5.04 b82. FUN_00224104 is NON_MATCHING: see the comment on it. */
/* FUN_00224104 appends a pointer to a list (include/grezzo/class_0063c0c8.h). Written from the game's code; no assert
 * string names the file. */
#include "global.h"
#include "grezzo/class_0063c0c8.h"

#ifdef NON_MATCHING
// 5 words off. It matches with the append in a method of the list that nothing shows the game has, which is
// steering (CONTRIBUTING section 6).
extern "C" void FUN_00224104(Unk63C0C8* self, void* item) {
    self->list.items[self->list.count++] = item;
}
#endif
