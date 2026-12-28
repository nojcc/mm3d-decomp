/* armcc 5.04 b82 matched TU. */
/* FUN_002310a0 (0x2310A0): frees an object's three models, takes its archive down when it is set up, frees its read
 * request and its block of the heap D_0072F7F0, and clears them. Callers 0x1F6FDC, 0x2246A0 and 0x22F6D4 keep the
 * object at +0x270 of their own; 0x3A8D8C calls it too. Its class is not known. Written from the game's code. */
#include "global.h"
#include "grezzo/class_00639d78.h"
#include "grezzo/class_0063ba7c.h"

typedef struct Unk2310A0 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ Unk639D78* unk_04; // the read request
    /* 0x08 */ ZARInfo unk_08;
    /* 0xA4 */ void* unk_A4[3]; // models
    /* 0xB0 */ void* unk_B0;    // from the heap D_0072F7F0
    /* 0xB4 */ char unk_B4[0x1];
    /* 0xB5 */ u8 unk_B5; // set once unk_08 is set up
} Unk2310A0;

extern "C" {

void FUN_002310a0(Unk2310A0* self) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (self->unk_A4[i] != NULL) {
            FUN_001ee4b4(FUN_001f19e8(), self->unk_A4[i]);
            self->unk_A4[i] = NULL;
        }
    }

    if (self->unk_B5) {
        FUN_00131968(FUN_001d6f7c());
        FUN_001e456c(&self->unk_08);
        self->unk_B5 = 0;
    }

    FUN_001de154(self->unk_04);
    self->unk_04 = NULL;
    FUN_001dace8(D_0072F7F0, self->unk_B0);
    self->unk_B0 = NULL;
}
}
