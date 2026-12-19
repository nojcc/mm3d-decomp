/* armcc 5.04 b82 matched TU. */
/* FUN_005d7a0c, which sets a flag on each node of a Unk63B65C child's list (include/grezzo/class_0063b65c.h). No
 * assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063b65c.h"

extern "C" {

void FUN_005d7a0c(Unk63B65CChild* child, bool flag) {
    Unk63B564Node* node;

    for (node = child->nodes; node != NULL; node = node->next) {
        node->SetFlag(flag);
    }
}
}
