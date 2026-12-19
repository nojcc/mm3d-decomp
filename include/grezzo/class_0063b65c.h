// The class whose vtable address point is 0x63B65C (header at 0x63B654); the code at 0x1B5EE8 refers to it. It holds
// up to 16 children at 0x90; slot 4 passes a flag on to each. No assert string names it.
#ifndef MM3D_CLASS_0063B65C_H
#define MM3D_CLASS_0063B65C_H

#include "grezzo/class_0063b564.h"

// A child: the head of a list of nodes at 0x130.
struct Unk63B65CChild {
    /* 0x000 */ char unk_000[0x130];
    /* 0x130 */ Unk63B564Node* nodes;
};

extern "C" {
// Sets the flag on each of the child's nodes (Unk63B564Node::SetFlag).
void FUN_005d7a0c(Unk63B65CChild* child, bool flag); // 0x5D7A0C
}

struct Unk63B65C {
    Unk63B65CChild* GetChild(s32 i) {
        if (i > 15) {
            return NULL;
        }
        return children[i];
    }
    void FUN_005d9e84(bool flag); // [4] 0x5D9E84: stores the flag and passes it to every child

    /* 0x00 */ void* vtable;
    /* 0x04 */ char unk_04[0xA];
    /* 0x0E */ bool flag;
    /* 0x0F */ char unk_0F[0x81];
    /* 0x90 */ Unk63B65CChild* children[16];
};

#endif
