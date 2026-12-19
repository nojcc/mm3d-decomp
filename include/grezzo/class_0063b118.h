// The class whose vtable address point is 0x63B118 (header at 0x63B110): both slots pass their arguments, with the
// object itself first, to the listener at 0x18 when there is one. No assert string names it.
#ifndef MM3D_CLASS_0063B118_H
#define MM3D_CLASS_0063B118_H

#include "global.h"

struct Unk63B118;

struct Unk63B118Listener {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08(Unk63B118* owner, void* arg0, void* arg1, void* arg2);
    virtual s32 vfunc_0C(Unk63B118* owner, void* arg0, void* arg1);
};

struct Unk63B118 {
    void vfunc_00(void* arg0, void* arg1, void* arg2); // [0] 0x5D1648: the listener's slot 2
    s32 vfunc_04(void* arg0, void* arg1);              // [1] 0x5D160C: the listener's slot 3, else 0

    /* 0x00 */ void* vtable;
    /* 0x04 */ char unk_04[0x14];
    /* 0x18 */ Unk63B118Listener* listener;
};

#endif
