// A node of a circular doubly linked list (next +0x18, prev +0x1C) that also has a parent (+0x10) and a word at +0x30
// which marks the parent FUN_00145a24 inserts in front of. The callers 0x116C18, 0x145A84 and 0x145B5C are not named,
// and no assert string names the class.
#ifndef MM3D_GREZZO_UNK_145A24_H
#define MM3D_GREZZO_UNK_145A24_H

#include "types.h"

struct Unk145A24Node {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ Unk145A24Node* parent;
    /* 0x14 */ Unk145A24Node* unk_14; // the node whose parent is this one (FUN_00145bbc)
    /* 0x18 */ Unk145A24Node* next;
    /* 0x1C */ Unk145A24Node* prev;
    /* 0x20 */ char unk_20[0x10];
    /* 0x30 */ s32 unk_30; // above 0: free, its size in bytes up to unk_14 (0x145BD8); ends FUN_00145a24's walk
};

// The heap whose blocks the nodes are; the callers give its head to FUN_00145a24 as the free list.
struct Unk145A24Heap : Unk145A24Node {
    /* 0x34 */ char unk_34[0x20];
    /* 0x54 */ s32 unk_54; // one less for each block FUN_00145bbc joins to its neighbour
};

extern "C" void FUN_00145a24(Unk145A24Node* list, Unk145A24Node* node);           // 0x145A24
extern "C" Unk145A24Node* FUN_00145bbc(Unk145A24Heap* heap, Unk145A24Node* node); // 0x145BBC

#endif
