/* armcc 5.04 b82 matched TU. */
/* The intrusive list's out-of-line functions (include/grezzo/link_list.h), which code all over the game calls. No
 * assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/link_list.h"

LinkList::Iterator LinkList::Remove(LinkNode* node) {
    LinkNode* next = node->next;
    LinkNode* prev = node->prev;

    next->prev = prev;
    prev->next = next;
    count--;
    node->next = NULL;
    node->prev = NULL;
    return Iterator(next);
}

LinkList::Iterator LinkList::Insert(Iterator pos, LinkNode* node) {
    LinkNode* prev = pos.node->prev;

    node->next = pos.node;
    node->prev = prev;
    pos.node->prev = node;
    prev->next = node;
    count++;
    return Iterator(node);
}
