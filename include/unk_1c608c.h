// A node of the balanced tree (an AA tree with parent links) that FUN_001c5fdc (0x1C5FDC) inserts into, as far as
// FUN_001c608c, FUN_001cda58 and FUN_001cdaa4 read it.
#ifndef MM3D_UNK_1C608C_H
#define MM3D_UNK_1C608C_H

#include "types.h"

typedef struct Unk1C608C {
    /* 0x0 */ struct Unk1C608C* unk_0; // left
    /* 0x4 */ struct Unk1C608C* unk_4; // right
    /* 0x8 */ struct Unk1C608C* unk_8; // parent
    /* 0xC */ u8 unk_C;                // level
} Unk1C608C;

#ifdef __cplusplus
extern "C" {
#endif
void FUN_001cda58(Unk1C608C** link); // 0x1CDA58: rotates right when the left child's level equals the node's
void FUN_001cdaa4(Unk1C608C** link); // 0x1CDAA4: rotates left when the right-right grandchild's level does
#ifdef __cplusplus
}
#endif

#endif
