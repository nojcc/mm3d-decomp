// The classes whose vtable address points are 0x63B344 and 0x63B35C: each moves its finished items from an active list
// (at 0x20) to a free list (at 0x14). Their items link through a node at 0x44 and 0x80. No assert string names them.
#ifndef MM3D_CLASS_0063B344_H
#define MM3D_CLASS_0063B344_H

#include "grezzo/link_list.h"

extern "C" {
// Stops the object at obj; unread.
void FUN_005d1114(void* obj); // 0x5D1114
}

struct Unk63B344Item {
    bool FUN_005d84c0(); // 0x5D84C0: whether the item has finished
    void FUN_005d84dc(); // 0x5D84DC

    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ char unk_0C[0x18];
    /* 0x24 */ void* unk_24;
    /* 0x28 */ char unk_28[0x14];
    /* 0x3C */ void* unk_3C;
    /* 0x40 */ char unk_40[0x4];
    /* 0x44 */ LinkNode link;
};

struct Unk63B35CItem {
    bool FUN_005d9ad0(); // 0x5D9AD0: whether the item has finished
    void FUN_005d9aec(); // 0x5D9AEC

    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ char unk_0C[0x18];
    /* 0x24 */ void* unk_24;
    /* 0x28 */ char unk_28[0x50];
    /* 0x78 */ void* unk_78;
    /* 0x7C */ char unk_7C[0x4];
    /* 0x80 */ LinkNode link;
};

// A list position that reaches its item through the link's offset.
template <typename T, int offset> struct Unk63B344Iter {
    Unk63B344Iter(LinkNode* node) : node(node) {
    }
    bool operator!=(const Unk63B344Iter& other) const {
        return node != other.node;
    }
    T* operator->() const {
        return (T*)((char*)node - offset);
    }

    LinkNode* node;
};

struct Unk63B344 {
    void FUN_0061c3bc(); // [0] 0x61C3BC

    /* 0x00 */ void* vtable;
    /* 0x04 */ char unk_04[0x10];
    /* 0x14 */ LinkList freeList;
    /* 0x20 */ LinkList activeList;
};

struct Unk63B35C {
    void FUN_0061c420(); // [0] 0x61C420

    /* 0x00 */ void* vtable;
    /* 0x04 */ char unk_04[0x10];
    /* 0x14 */ LinkList freeList;
    /* 0x20 */ LinkList activeList;
};

#endif
