/* armcc 5.04 b82 matched TU. */
/* Unk63AC50's constructor (0x5C5F98, include/grezzo/class_0063aa60.h): its widget's. FUN_005c58a8 (0x5C58A8): the
 * pane of a layout with a name. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). Written from the game's code. */
#include "grezzo/class_0063aa60.h"
#include "grezzo/class_0063ab30.h"
#include <string.h>

Unk63AC50::Unk63AC50() {
}

extern "C" Unk63AC50* FUN_005c58a8(Unk63AB30* self, const char* name) {
    s32 i;

    for (i = 0; i < self->unk_148; i++) {
        if (self->unk_144[i] == NULL) {
            continue;
        }
        if (strcmp(self->unk_144[i]->widget.name, name) == 0) {
            return self->unk_144[i];
        }
    }
    return NULL;
}
