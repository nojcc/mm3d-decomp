/* armcc 5.04 b82 matched TU. */
/* FUN_005b517c (0x5B517C): destroys the frame's two parts. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063c104.h"

typedef struct Unk5B517C {
    /* 0x00 */ void* unk_00;
    /* 0x04 */ void* unk_04;
} Unk5B517C;

extern "C" {

Unk5B517C* FUN_005b517c(Unk5B517C* self) {
    if (self->unk_00 != NULL) {
        FUN_00160e94(self->unk_00);
        FUN_0012b214(self->unk_00);
        FUN_001de154(self->unk_00);
        self->unk_00 = NULL;
    }
    if (self->unk_04 != NULL) {
        FUN_001dace8(D_0072F7F0, self->unk_04);
        self->unk_04 = NULL;
    }
    return self;
}
}
