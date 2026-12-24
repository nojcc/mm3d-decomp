/* armcc 5.04 b82 matched TU. */
/* FUN_001162b4 (0x1162B4): frees the three buffers that are done. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063c104.h"

struct Unk1162B4 {
    u32 a;
    void* unk_04[3];
};

extern "C" {

void FUN_001162b4(Unk1162B4* self) {
    u32 i;

    for (i = 0; i < 3; i++) {
        if (self->unk_04[i] != NULL && FUN_001cdb04(self->unk_04[i])) {
            FUN_0012b214(self->unk_04[i]);
            FUN_001de154(self->unk_04[i]);
            self->unk_04[i] = NULL;
        }
    }
}
}
