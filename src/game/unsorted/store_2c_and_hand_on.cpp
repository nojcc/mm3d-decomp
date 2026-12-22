/* armcc 5.04 b82 matched TU. */
/* FUN_002234c0 (0x2234C0): stores its second argument at +0x2C and hands it to FUN_0020af54 with the object at +0x34,
 * when there is one. Written from the game's code. */
#include "global.h"

typedef struct Unk2234C0 {
    /* 0x0 */ char unk_0[0x2C];
    /* 0x2C */ u32 unk_2C;
    /* 0x30 */ char unk_30[0x4];
    /* 0x34 */ char* unk_34;
} Unk2234C0;

extern "C" {

void FUN_0020af54(char* self, uint32_t value); // 0x20AF54

void FUN_002234c0(Unk2234C0* self, u32 value) {
    self->unk_2C = value;
    if (self->unk_34 != NULL) {
        FUN_0020af54(self->unk_34, value);
    }
}
}
