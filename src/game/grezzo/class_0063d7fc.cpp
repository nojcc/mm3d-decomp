/* armcc 5.04 b82 matched TU. */
/* The code-point counting message visitor (include/grezzo/class_0063d7fc.h). No assert string names the file, so
 * the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063d7fc.h"

extern "C" {

void FUN_006094e0(Unk63D7FC* self, const UnkEncodedString* text) {
    self->count += FUN_00613968(text);
}

} // extern "C"
