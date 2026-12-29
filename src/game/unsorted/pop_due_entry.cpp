/* armcc 5.04 b82 matched TU. */
/* FUN_001d6e84 (0x1D6E84): takes the first entry of the list off if it is due, runs its callback and returns its word.
 * Written from the game's code. */
#include "global.h"
#include "sound/iterator.h"
#include "sound/voice.h"

struct Unk1D6E84Node;
typedef void (*Unk1D6E84Callback)(struct Unk1D6E84Node* node, s32 event, void* arg);

typedef struct Unk1D6E84Node {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ void* data;
    /* 0x0C */ Unk1D6E84Callback callback;
    /* 0x10 */ void* arg;
    /* 0x14 */ char unk_14[0x2C];
    /* 0x40 */ s32 time;
    /* 0x44 */ char unk_44[0x14];
    /* 0x58 */ LinkNode link;
} Unk1D6E84Node;

typedef struct Unk1D6E84 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ SoundList<Unk1D6E84Node, 0x58> nodes;
} Unk1D6E84;

extern "C" {

void* FUN_001d6e84(Unk1D6E84* self, s32 time) {
    Unk1D6E84Node* node;
    void* data;
    Unk1D6E84Callback callback;
    void* arg;

    if (self->nodes.list.count == 0 || (node = self->nodes.GetFirst())->time > time) {
        return NULL;
    }
    data = node->data;
    callback = node->callback;
    arg = node->arg;
    FUN_001d0d28(node);
    FUN_001d0cc0(node);
    if (callback != NULL) {
        callback(node, 2, arg);
    }
    return data;
}
}
