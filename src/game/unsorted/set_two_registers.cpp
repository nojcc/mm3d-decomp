/* armcc 5.04 b82 matched TU. */
/* FUN_005ecf30 (0x5ECF30): sets the two registers' values for the shader. Written from the game's code. */
#include "global.h"

typedef struct Unk5ECF30 {
    /* 0x00 */ void* unk_00;
} Unk5ECF30;

extern "C" {

void FUN_005ecf30(Unk5ECF30* self, const void* data) {
    u32 zero = 0;

    FUN_001674cc(self->unk_00, 230, 1, 0, 15, &zero);
    FUN_001674cc(self->unk_00, 232, 128, 0, 15, data);
}
}
