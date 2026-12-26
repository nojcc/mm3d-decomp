// The classes whose vtable address points are 0x63B344 and 0x63B35C: each moves its finished items from an active list
// (at 0x20) to a free list (at 0x14). Their items link through a node at 0x44 and 0x80. No assert string names them.
#ifndef MM3D_SOUND_UNK_63B344_H
#define MM3D_SOUND_UNK_63B344_H

#include "sound/archive.h"
#include "sound/iterator.h"
#include "sound/loader.h"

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

// What a sequence plays: its file, those of its banks and of their waves.
struct Unk5D9890Result {
    Unk5D9890Result() : sequence(NULL) {
        for (s32 i = 0; i < 4; i++) {
            banks[i] = NULL;
            waves[i] = NULL;
            on[i] = 0;
        }
    }

    /* 0x00 */ const void* sequence;
    /* 0x04 */ const void* banks[4];
    /* 0x14 */ const void* waves[4];
    /* 0x24 */ s8 on[4];
}; // size = 0x28

// The loading thread's task for a wave sound.
struct Unk63B548 : Unk63B4E4 {
    Unk63B548() : archive(NULL), files(NULL), owner(NULL) {
        unk_30 = NULL;
        unk_34 = NULL;
        unk_38 = NULL;
    }
    virtual void vfunc_00(); // [0] 0
    virtual void vfunc_08(); // [2] 0x5D83A4

    bool FUN_005d84c0(); // 0x5D84C0: whether it is not over yet
    void FUN_005d84dc(); // 0x5D84DC: puts its entry back in a list

    /* 0x1C */ Unk63B0D4* archive;
    /* 0x20 */ struct Unk63B168* files;
    /* 0x24 */ Unk5D1114* owner;
    /* 0x28 */ Unk5D5F2C item;
    /* 0x30 */ void* unk_30;
    /* 0x34 */ void* unk_34;
    /* 0x38 */ void* unk_38;
    /* 0x3C */ Unk5D1114Entry* entry;
    /* 0x40 */ u8 ok;
    /* 0x44 */ SoundListNode link;
}; // size = 0x4C

// The one for a sequence, with up to four banks.
struct Unk63B640 : Unk63B4E4 {
    Unk63B640() : archive(NULL), files(NULL), owner(NULL) {
    }
    virtual void vfunc_00(); // [0] 0
    virtual void vfunc_08(); // [2] 0x5D9890

    bool FUN_005d9ad0(); // 0x5D9AD0: whether it is not over yet
    void FUN_005d9aec(); // 0x5D9AEC: puts its entry back in a list

    /* 0x1C */ Unk63B0D4* archive;
    /* 0x20 */ struct Unk63B168* files;
    /* 0x24 */ Unk5D1114* owner;
    /* 0x28 */ Unk5D5F2C sequence;
    /* 0x30 */ Unk5D5F2C banks[4];
    /* 0x50 */ Unk5D9890Result result;
    /* 0x78 */ Unk5D1114Entry* entry;
    /* 0x7C */ u8 ok;
    /* 0x80 */ SoundListNode link;
}; // size = 0x88

struct Unk63B344 {
    void FUN_0061c3bc(); // [0] 0x61C3BC

    // Takes an item back: at once when it has finished, and later otherwise.
    void Free(Unk63B548* item) {
        if (!FUN_001517c0(&item->event)) {
            activeList.PushBack(item);
            return;
        }
        if (item->entry != NULL) {
            FUN_005d1114(item->owner, item->entry);
        }
        freeList.PushBack(item);
    }

    /* 0x00 */ void* vtable;
    /* 0x04 */ SoundListNode link;
    /* 0x0C */ u8* memory;
    /* 0x10 */ u32 memorySize;
    /* 0x14 */ SoundList<Unk63B548, 0x44> freeList;
    /* 0x20 */ SoundList<Unk63B548, 0x44> activeList;
};

struct Unk63B35C {
    void FUN_0061c420(); // [0] 0x61C420

    // Takes an item back, as the other does.
    void Free(Unk63B640* item) {
        if (!FUN_001517c0(&item->event)) {
            activeList.PushBack(item);
            return;
        }
        if (item->entry != NULL) {
            FUN_005d1114(item->owner, item->entry);
        }
        freeList.PushBack(item);
    }

    /* 0x00 */ void* vtable;
    /* 0x04 */ SoundListNode link;
    /* 0x0C */ u8* memory;
    /* 0x10 */ u32 memorySize;
    /* 0x14 */ SoundList<Unk63B640, 0x80> freeList;
    /* 0x20 */ SoundList<Unk63B640, 0x80> activeList;
};

#endif
