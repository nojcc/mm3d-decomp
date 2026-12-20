/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63BC70 (include/grezzo/class_0063bc70.h): its destructor, which hands unk_08 and unk_18 back
 * through FUN_0061bd64 and FUN_0061bb88 while unk_04 is set. Defining it emits the vtable (_ZTV9Unk63BC70 at
 * 0x63BC68); slot 1, the deleting destructor, is 0 in the game (symbols/vtable_zeros.csv). No assert string names the
 * file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063bc70.h"

Unk63BC70::~Unk63BC70() {
    Finalize();
}
