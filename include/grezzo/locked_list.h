// A circular doubly linked list guarded by a critical section: the global lists at 0x7B2E14 and 0x7C16E0
// (src/game/unsorted/swapped_arg_calls.cpp) are two of them. No assert string names the class.
#ifndef MM3D_GREZZO_LOCKED_LIST_H
#define MM3D_GREZZO_LOCKED_LIST_H

#include "global.h"

struct LockedListNode {
    /* 0x00 */ LockedListNode* next;
    /* 0x04 */ LockedListNode* prev;
    /* 0x08 */ u32 unk_08; // cleared with the links when the node is removed
    /* 0x0C */ u32 unk_0C;
};

struct LockedList {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ LockedListNode* head;
    /* 0x0C */ OsCriticalSection lock;
};

extern LockedList D_007C16E0;

extern "C" {
void* FUN_00151994(LockedList* self, void* node, u32 size, u32 align); // 0x151994: takes size bytes for a node
void* FUN_005c71b8(void* node, u32 size);                              // 0x5C71B8: on D_007C16E0, by 0x1000
}

#endif
