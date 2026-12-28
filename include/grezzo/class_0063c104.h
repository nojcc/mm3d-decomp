// The class whose vtable address point is 0x63C104 (header at 0x63C0FC): up to three files being loaded. The one object
// is at 0x72F7E0 (FUN_00240a4c). No assert string names it. Its vtable has only the two destructor slots.
#ifndef MM3D_CLASS_0063C104_H
#define MM3D_CLASS_0063C104_H

#include "grezzo/class_00639d78.h"

struct Unk63C104 {
    virtual ~Unk63C104(); // [0] 0x5EF754, [1] 0 (--vfe removed the deleting one)

    /* 0x04 */ Unk639D78* requests[3];
};

extern "C" {
extern Unk63C104 D_0072F7E0;                                    // 0x72F7E0: the one object
void FUN_001162b4(Unk63C104* self);                             // 0x1162B4: frees the requests that are done
bool FUN_00240de0(Unk63C104* self, const char* path, u32 arg2); // 0x240DE0: starts loading a file
}

#endif
