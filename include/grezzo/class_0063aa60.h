// The class whose vtable address point is 0x63AA60 (header at 0x63AA58), a layout builder, declared in z3Dlayout.h. It
// runs twice over the layout's data: with unk_4A set it only adds up the sizes of what it would build (unk_40);
// otherwise it builds each object in place in its arena (base 0x30, capacity 0x34, used 0x38) and records it in the
// layout at 0x24. Slot 1 (0x5C4978) and the failure path of slot 7 call 0x5C46BC, which stops the build. No assert
// string names it.
#ifndef MM3D_CLASS_0063AA60_H
#define MM3D_CLASS_0063AA60_H

#include "global.h"

// The 0x140-byte object slot 2 builds (vtable 0x63AC50): a UiWidget at 0x04 (its constructor is 0x5C5770).
struct Unk63AC50 {
    Unk63AC50();                         // 0x5C5F98
    void Init(void* layout, void* data); // 0x5C525C: the widget's
    virtual void vfunc_00();

    /* 0x004 */ UiWidget widget;
};

// The 0x18-byte object slot 7 builds (vtable 0x63AAC8).
struct Unk63AAC8 {
    Unk63AAC8();           // 0x5C4EBC
    void Init(void* data); // 0x5C4E84
    virtual void vfunc_00();

    /* 0x04 */ char unk_04[0x14];
};

struct Unk63AA60Layout {
    /* 0x000 */ char unk_000[0x144];
    /* 0x144 */ Unk63AC50** unk_144;
    /* 0x148 */ char unk_148[0x4];
    /* 0x14C */ Unk63AAC8** unk_14C;
};

#endif
