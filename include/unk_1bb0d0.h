#ifndef UNK_1BB0D0_H
#define UNK_1BB0D0_H

#include "types.h"

typedef struct Unk1BB0D0Node {
    /* 0x0 */ struct Unk1BB0D0Node* left;
    /* 0x4 */ struct Unk1BB0D0Node* right;
} Unk1BB0D0Node;

// A tree whose empty branches point to its own node nil.
typedef struct Unk1BB0D0 {
    /* 0x00 */ Unk1BB0D0Node* root;
    /* 0x04 */ Unk1BB0D0Node nil;
    /* 0x0C */ Unk1BB0D0Node* unk_0C;
    /* 0x10 */ char unk_10[0x4];
    /* 0x14 */ Unk1BB0D0Node* unk_14;
    /* 0x18 */ Unk1BB0D0Node* unk_18;
    /* 0x1C */ u32 unk_1C;
    /* 0x20 */ void (*free)(struct Unk1BB0D0* self, Unk1BB0D0Node* node);
} Unk1BB0D0;

extern "C" {
void FUN_001bb0d0(Unk1BB0D0* self, Unk1BB0D0Node* node); // 0x1BB0D0
}

#endif
