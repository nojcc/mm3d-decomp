/* armcc 5.04 b82 matched TU. */
/* FUN_005b517c (0x5B517C): destroys the frame's two parts, the first a request to read a file. Written from the game's
 * code. */
#include "grezzo/class_00639d78.h"

typedef struct Unk5B517C {
    /* 0x00 */ Unk639D78* request;
    /* 0x04 */ void* unk_04;
} Unk5B517C;

extern "C" {

Unk5B517C* FUN_005b517c(Unk5B517C* self) {
    if (self->request != NULL) {
        FUN_00160e94(self->request);
        FUN_0012b214(self->request);
        FUN_001de154(self->request);
        self->request = NULL;
    }
    if (self->unk_04 != NULL) {
        FUN_001dace8(D_0072F7F0, self->unk_04);
        self->unk_04 = NULL;
    }
    return self;
}
}
