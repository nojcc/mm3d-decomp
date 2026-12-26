// The sound library's intrusive lists (include/grezzo/link_list.h) whose nodes are at an offset in their objects, and a
// position in one. Positions are compared by value, which is what makes RVCT rebuild the end inside a loop, as the game
// does.
#ifndef MM3D_SOUND_ITERATOR_H
#define MM3D_SOUND_ITERATOR_H

#include "grezzo/link_list.h"

template <class T, int offset> struct SoundListIterator {
    SoundListIterator(LinkNode* node) : node(node) {
    }
    SoundListIterator operator++(int) {
        SoundListIterator old(*this);

        node = node->next;
        return old;
    }
    T* Get() const {
        return (T*)((u8*)node - offset);
    }
    T* operator->() const {
        return Get();
    }
    friend bool operator==(SoundListIterator a, SoundListIterator b) {
        return a.node == b.node;
    }
    friend bool operator!=(SoundListIterator a, SoundListIterator b) {
        return !(a == b);
    }

    LinkNode* node;
};

// A node that starts out of any list.
struct SoundListNode : LinkNode {
    SoundListNode() {
        next = NULL;
        prev = NULL;
    }
};

// A list of T, linked through their node at offset.
template <class T, int offset> struct SoundList {
    typedef SoundListIterator<T, offset> Iterator;

    static LinkNode* ToNode(T* item) {
        return (LinkNode*)((u8*)item + offset);
    }
    void Erase(Iterator it) {
        list.Remove(it.node);
    }
    void Remove(T* item) {
        Erase(Iterator(ToNode(item)));
    }
    void Insert(Iterator pos, T* item) {
        list.Insert(LinkList::Iterator(pos.node), ToNode(item));
    }
    T* GetFirst() const {
        return Iterator(list.head.next).Get();
    }
    void PushBack(T* item) {
        LinkList::Iterator end = list.End();

        list.Insert(end, ToNode(item));
    }

    /* 0x0 */ LinkList list;
}; // size = 0xC

#endif
