/* armcc 5.04 b82 matched TU. */
/* Links a node into the list of include/grezzo/unk_145a24.h. No assert string names the file.
 * FUN_00145bbc (0x145BBC) joins a freed block with the free blocks next to it, and returns the one that is left;
 * 0x116C18 and 0x145A84 call it after FUN_00145a24, and 0x145B5C runs on into it. */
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

// Takes a block out of the free list and out of the chain of blocks.
static inline void Unk145A24_Remove(Unk145A24Node* node) {
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->parent->unk_14 = node->unk_14;
    node->unk_14->parent = node->parent;
}

Unk145A24Node* FUN_00145bbc(Unk145A24Heap* heap, Unk145A24Node* node) {
    Unk145A24Node* next = node->unk_14;
    Unk145A24Node* parent;

    if ((next->unk_30 > 0) && ((u8*)node + node->unk_30 == (u8*)next)) {
        node->unk_30 += next->unk_30;
        Unk145A24_Remove(next);
        heap->unk_54--;
    }

    parent = node->parent;

    if ((parent->unk_30 > 0) && ((u8*)node - parent->unk_30 == (u8*)parent)) {
        parent->unk_30 += node->unk_30;
        Unk145A24_Remove(node);
        node = parent;
        heap->unk_54--;
    }

    return node;
}
}
