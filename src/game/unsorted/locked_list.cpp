/* armcc 5.04 b82 matched TU. */
/* Removes a node from a LockedList (include/grezzo/locked_list.h) under its lock. Written from the game's code; no
 * assert string names the file. */
#include "global.h"
#include "grezzo/locked_list.h"
#include "grezzo/os_scoped_lock.h"

extern "C" {

void FUN_00162100(LockedList* list, LockedListNode* node) {
    OsScopedLockArg lock(&list->lock);

    if (node->next == node) {
        list->head = NULL;
    } else {
        if (list->head == node) {
            list->head = list->head->prev;
        }
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }
    node->prev = NULL;
    node->next = NULL;
    node->unk_08 = 0;
    node->unk_0C = 0;
}
}
