/* FUN_005ef134 (0x5EF134): deletes the model at +0x58 of an object whose class has no header, through the model
 * maker (FUN_001f19e8, FUN_001ee4b4), and clears it. Three 8-byte thunks (0x44A32C, 0x493E80, 0x4B0AEC) pass their
 * second argument to it. Written from the game's code: no zeldaret counterpart. */
#include "global.h"

typedef struct Unk5EF134 {
    /* 0x00 */ char unk_00[0x58];
    /* 0x58 */ void* model;
} Unk5EF134;

extern "C" void FUN_005ef134(Unk5EF134* self) {
    if (self->model != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), self->model);
        self->model = NULL;
    }
}
