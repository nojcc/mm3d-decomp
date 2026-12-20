/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63B520 (include/grezzo/class_0063b520.h): its destructor, the key function, so this file emits
 * the vtable (_ZTV9Unk63B520 in symbols/data.csv; the deleting destructor in symbols/vtable_zeros.csv). No assert
 * string names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063b520.h"

Unk63B520::~Unk63B520() {
    Unk63B520Node* node;

    FUN_001d6aec();
    for (node = nodes; node != NULL; node = node->next) {
        if (node->unk_135) {
            node->FUN_001d6f38();
        }
    }
    for (node = nodes; node != NULL; node = node->next) {
        node->FUN_001d6f20();
    }
    nodes = NULL;
    unk_005 = 0;
}
