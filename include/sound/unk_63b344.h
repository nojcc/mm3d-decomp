// The classes whose vtable address points are 0x63B344 and 0x63B35C: each moves its finished items from an active list
// (at 0x20) to a free list (at 0x14). Their items link through a node at 0x44 and 0x80. No assert string names them.
#ifndef MM3D_SOUND_UNK_63B344_H
#define MM3D_SOUND_UNK_63B344_H

#include "sound/iterator.h"

// What an item belongs to: two lists that a sound's entry can wait in.
struct Unk5D1114Entry {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ u8 kind;
    /* 0x19 */ char unk_19[0x3];
    /* 0x1C */ LinkNode link;
};

struct Unk5D1114 {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ LinkList unk_18; // the entries of kind 2
    /* 0x24 */ LinkList unk_24; // the others
};

extern "C" {
void FUN_005d1114(Unk5D1114* owner, Unk5D1114Entry* entry); // 0x5D1114: puts the entry last in its list
}

struct Unk63B344Item {
    bool FUN_005d84c0(); // 0x5D84C0: whether the item has finished
    void FUN_005d84dc(); // 0x5D84DC

    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ char unk_0C[0x18];
    /* 0x24 */ Unk5D1114* unk_24;
    /* 0x28 */ char unk_28[0x14];
    /* 0x3C */ Unk5D1114Entry* unk_3C;
    /* 0x40 */ char unk_40[0x4];
    /* 0x44 */ LinkNode link;
};

struct Unk63B35CItem {
    bool FUN_005d9ad0(); // 0x5D9AD0: whether the item has finished
    void FUN_005d9aec(); // 0x5D9AEC

    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ char unk_0C[0x18];
    /* 0x24 */ Unk5D1114* unk_24;
    /* 0x28 */ char unk_28[0x50];
    /* 0x78 */ Unk5D1114Entry* unk_78;
    /* 0x7C */ char unk_7C[0x4];
    /* 0x80 */ LinkNode link;
};

struct Unk63B344 {
    void FUN_0061c3bc(); // [0] 0x61C3BC

    // Takes an item back: at once when it has finished, and later otherwise.
    void Free(Unk63B344Item* item) {
        if (!FUN_001517c0(item->unk_0C)) {
            activeList.PushBack(item);
            return;
        }
        if (item->unk_3C != NULL) {
            FUN_005d1114(item->unk_24, item->unk_3C);
        }
        freeList.PushBack(item);
    }

    /* 0x00 */ void* vtable;
    /* 0x04 */ char unk_04[0x10];
    /* 0x14 */ SoundList<Unk63B344Item, 0x44> freeList;
    /* 0x20 */ SoundList<Unk63B344Item, 0x44> activeList;
};

struct Unk63B35C {
    void FUN_0061c420(); // [0] 0x61C420

    /* 0x00 */ void* vtable;
    /* 0x04 */ char unk_04[0x10];
    /* 0x14 */ SoundList<Unk63B35CItem, 0x80> freeList;
    /* 0x20 */ SoundList<Unk63B35CItem, 0x80> activeList;
};

#endif
