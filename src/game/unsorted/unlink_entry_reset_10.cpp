/* armcc 5.04 b82 matched TU. */
/* FUN_0014d774 (0x14D774): unlinks the entry whose data its second argument points to (0x10 bytes after its links),
 * resets the word at +0x10 to the one at +4 and frees the entry into the heap at DAT_0072f7f0. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk14D774Node Unk14D774Node;

struct Unk14D774Node {
    /* 0x0 */ Unk14D774Node* next;
    /* 0x4 */ Unk14D774Node* prev;
};

typedef struct Unk14D774 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ char unk_8[0x8];
    /* 0x10 */ u32 unk_10;
} Unk14D774;

extern "C" {

void FUN_001dace8(void* heap, void* ptr); // 0x1DACE8

void FUN_0014d774(Unk14D774* self, u8* data) {
    if (data != NULL) {
        Unk14D774Node* node = (Unk14D774Node*)(data - 0x10);

        node->prev->next = node->next;
        node->next->prev = node->prev;
        self->unk_10 = self->unk_4;
        FUN_001dace8(DAT_0072f7f0, node);
    }
}
}
