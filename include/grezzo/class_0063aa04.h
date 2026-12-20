// The class whose vtable address point is 0x63AA04 (header at 0x63A9FC): slot 0 (0x5DB20C) is empty, slots 2 and 3
// (0x5DB1E4, 0x5DB1F8) both set the flag at +0x1AD of the object at +4, and slot 6 is 0x5A2A28. No assert string
// names it.
#ifndef MM3D_CLASS_0063AA04_H
#define MM3D_CLASS_0063AA04_H

#include "global.h"

// The object at Unk63AA04's +4, as far as its slots read it.
struct Unk63AA04Target {
    /* 0x000 */ char unk_000[0x1AD];
    /* 0x1AD */ u8 unk_1AD;
};

struct Unk63AA04 {
    virtual ~Unk63AA04();    // [0] 0x5DB20C (empty), [1] 0
    virtual void vfunc_08(); // [2] 0x5DB1E4: sets target->unk_1AD
    virtual void vfunc_0C(); // [3] 0x5DB1F8: the same

    /* 0x04 */ Unk63AA04Target* target;
};

#endif
