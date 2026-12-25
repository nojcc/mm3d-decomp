/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C104. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c104.h"

Unk63C104::~Unk63C104() {
    u32 i;

    for (i = 0; i < 3; i++) {
        if (requests[i] != NULL) {
            FUN_001de154(requests[i]);
            requests[i] = NULL;
        }
    }
}

// Queues a request to read the file, in the first free place; false when there is none.
bool FUN_00240de0(Unk63C104* self, const char* path, u32 arg2) {
    u32 i;

    for (i = 0; i < 3; i++) {
        if (self->requests[i] == NULL) {
            Unk639D78* request = FUN_0020a9dc(path);

            request->SetUnk0C(arg2);
            FUN_0024115c(request, 0);
            FUN_001f1990(&D_006F8180, request);
            self->requests[i] = request;
            return true;
        }
    }
    return false;
}
