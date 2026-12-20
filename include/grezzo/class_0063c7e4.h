// The class whose vtable address point is 0x63C7E4 (header at 0x63C7DC): slot 0 (0x5FCF80) plays sound 0x10007F5 and
// slot 1 (0x5FCF8C) stops it and 0x10007F6; slots 10 and 11 are 0x5FD1A0 and 0x5FD138. No assert string names it.
#ifndef MM3D_CLASS_0063C7E4_H
#define MM3D_CLASS_0063C7E4_H

#include "global.h"

struct Unk63C7E4 {
    virtual void vfunc_00(); // [0] 0x5FCF80: Audio_PlaySfx(0x10007F5)
    virtual void vfunc_04(); // [1] 0x5FCF8C: stops 0x10007F5 and 0x10007F6
};

#endif
