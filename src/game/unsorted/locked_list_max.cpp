/* armcc 5.04 b82 matched TU. */
/* FUN_00116db8: under the lock at +0x58, walks the list at +0x40 and takes the largest non-negative +0x30 of its
 * nodes, then drops it: the game's code computes the maximum and never uses it. Written from the game's code; no
 * assert string names the file. */
#include "global.h"
#include "grezzo/os_scoped_lock.h"

struct Unk116DB8Node {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ Unk116DB8Node* next;
    /* 0x18 */ char unk_18[0x18];
    /* 0x30 */ s32 unk_30;
};

struct Unk116DB8 {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ Unk116DB8Node* list;
    /* 0x44 */ char unk_44[0x14];
    /* 0x58 */ OsCriticalSection* lock;
};

extern "C" void FUN_00116db8(Unk116DB8* self) {
    u32 max = 0;
    Unk116DB8Node* node;
    Unk116DB8Node* head;

    FUN_00192be0(self->lock);
    head = self->list;
    node = head->next;
    while (head != node) {
        s32 v = node->unk_30;

        node = node->next; // the game steps to the next node before it tests this one's value
        if (v >= 0 && max < v) {
            max = v;
        }
    }
    FUN_00192c40(self->lock);
}
