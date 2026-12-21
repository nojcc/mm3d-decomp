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

#ifdef NON_MATCHING
// 0x154FAC: erases the node at it, by the first-to-last loop with Remove inlined. The game's structure, but armcc
// keeps the zero for the cleared node in ip and the previous node in r4, where the game has them the other way round.
LinkList::Iterator LinkList::Erase(Iterator it) {
    LinkNode* first = it.node;
    LinkNode* last = first->next;

    while (first != last) {
        first = Remove(first).node;
    }
    return Iterator(last);
}
#endif

#ifdef NON_MATCHING
// 0x165064: erases the nodes from first to before last, with Remove inlined. 8 words off, all registers: the game keeps
// the zero for the cleared nodes in r5 (pushed) and the count in r2, where armcc uses r2 and r4.
LinkList::Iterator LinkList::Erase(Iterator first, Iterator last) {
    while (first.node != last.node) {
        first.node = Remove(first.node).node;
    }
    return last;
}
#endif
