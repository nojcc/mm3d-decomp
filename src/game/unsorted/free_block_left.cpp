/* armcc 5.04 b82 matched TU. */
/* FUN_0060a4c4 (0x60A4C4): whether a free block of a size is left beyond what is in use. Written from the game's code.
 */
#include "global.h"

struct Unk60A4C4Node {
    Unk60A4C4Node* unk_0;
    Unk60A4C4Node* next;
    s32 unk_8;
    s32 size;
};
struct Unk60A4C4 {
    char unk_00[0xC];
    Unk60A4C4Node head;
    char p[4];
    u32 total;
    u32 used;
    u32 reserved;
};

extern "C" {

s32 FUN_0060a4c4(Unk60A4C4* self, u32 size) {
    Unk60A4C4Node* node;

    if (self->total - self->used > self->reserved + size) {
        node = &self->head;
        do {
            if (node->size > 0 && (u32)node->size >= size) {
                return true;
            }
            node = node->next;
        } while (node != &self->head);
    }
    return false;
}
}
