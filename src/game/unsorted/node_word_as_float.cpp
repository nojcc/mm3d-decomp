/* armcc 5.04 b82 matched TU. */
/* FUN_001c667c (0x1C667C): returns the word at +0xC of the object at +0xC as a float, or 0 without one. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk1C667CNode {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ s32 unk_C;
} Unk1C667CNode;

typedef struct Unk1C667C {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ Unk1C667CNode* node;
} Unk1C667C;

extern "C" {

f32 FUN_001c667c(Unk1C667C* self) {
    return (self->node == NULL) ? 0.0f : (f32)self->node->unk_C;
}
}
