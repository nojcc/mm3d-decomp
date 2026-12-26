// The class whose vtable address point is 0x63CEF8 (header at 0x63CEF0). No assert string names it.
// It derives from the class at 0x63C814 and keeps all its slots but 7.
#ifndef MM3D_CLASS_0063CEF8_H
#define MM3D_CLASS_0063CEF8_H

#include "grezzo/class_0063c814.h"

struct Unk63CEF8 : Unk63C814 {
    virtual ~Unk63CEF8();             // [0] 0x603B98, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_1C(void* arg); // [7] 0x603A48
};

#endif
