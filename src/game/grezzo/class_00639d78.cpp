/* armcc 5.04 b82 matched TU. */
/* The base class of the file requests, at vtable 0x639D78 (include/grezzo/class_00639d78.h). No assert string names the
 * file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here,
 * so this file emits the vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_00639d78.h"

Unk639D78::Unk639D78()
    : mgr(NULL), result(0xE7E3FFFF), unk_0C(0), size(0), data(NULL), done(false), flags(3), unk_1B(0) {
}

Unk639D78::~Unk639D78() {
    Wait();
}

void Unk639D78::vfunc_0C(Unk6F8180* mgr) {
    this->mgr = mgr;
}

void Unk639D78::vfunc_10() {
    done = true;
}
