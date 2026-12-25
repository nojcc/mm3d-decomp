// An intrusive doubly linked list: a count and a sentinel node, which is the list's end. Grezzo's code moves objects
// between such lists through the two out-of-line functions here; no assert string names them.
#ifndef MM3D_LINK_LIST_H
#define MM3D_LINK_LIST_H

#include "global.h"

struct LinkNode {
    /* 0x00 */ LinkNode* next;
    /* 0x04 */ LinkNode* prev;
};

struct LinkList {
    // A position in the list. Loops compare against End(), a fresh iterator each pass, so armcc rebuilds &head inside
    // the loop as the game does.
    struct Iterator {
        Iterator(LinkNode* node) : node(node) {
        }
        bool operator!=(const Iterator& other) const {
            return node != other.node;
        }

        LinkNode* node;
    };

    Iterator Remove(LinkNode* node);               // 0x1B4DDC: unlinks the node and clears it; returns the next
    Iterator Insert(Iterator pos, LinkNode* node); // 0x1B4E1C: links the node in before pos
    Iterator Erase(Iterator it);                   // 0x154FAC: erases the node at it; returns the next
    Iterator Erase(Iterator first, Iterator last); // 0x165064: erases the nodes from first to before last

    Iterator Begin() {
        return Iterator(head.next);
    }
    Iterator End() {
        return Iterator(&head);
    }
    void PushBack(LinkNode* node) {
        Insert(End(), node);
    }

    /* 0x00 */ s32 count;
    /* 0x04 */ LinkNode head;
}; // size = 0xC

// The list's iterator over nodes that start a T.
template <typename T> struct LinkListIterator : LinkList::Iterator {
    LinkListIterator(const LinkList::Iterator& it) : LinkList::Iterator(it) {
    }
    LinkListIterator& operator--() {
        node = node->prev;
        return *this;
    }
    T& operator*() const {
        return *(T*)node;
    }
};

#endif
