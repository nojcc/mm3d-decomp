/* armcc 5.04 b82 matched TU. */
/* Links a node into the list of include/grezzo/unk_145a24.h. No assert string names the file. */
#include "global.h"
#include "grezzo/unk_145a24.h"

extern "C" {

// Walks up from the node's parent to the first with unk_30 above 0; if that is the node itself, puts it at the head
// of the list, else in front of that one.
void FUN_00145a24(Unk145A24Node* list, Unk145A24Node* node) {
    Unk145A24Node* p = node->parent;

    while (p->unk_30 <= 0) {
        p = p->parent;
    }
    if (p == node) {
        list->next->prev = node;
        node->next = list->next;
        node->prev = list;
        list->next = node;
    } else {
        p->prev->next = node;
        node->next = p;
        node->prev = p->prev;
        p->prev = node;
    }
}
}
