/* armcc 5.04 b82 matched TU. */
/* Frees one model slot through FUN_004d196c. No assert string names the file. */
#include "global.h"
#include "game/actors/Eff_Change/z_eff_change.h"

extern "C" {

void FUN_0034fd44(char* self) {
    FUN_004d196c(self, self + 0x204, NULL);
}

void FUN_0039822c(char* self) {
    FUN_004d196c(self, self + 0x1F8, NULL);
}

void FUN_003d1ea4(char* self) {
    FUN_004d196c(self, self + 0x200, NULL);
}

void FUN_003dbe7c(char* self) {
    FUN_004d196c(self, self + 0x208, NULL);
}

void FUN_003f2d7c(EffChange* self) {
    FUN_004d196c(self, &self->model, NULL);
}

void FUN_00408f44(char* self) {
    FUN_004d196c(self, self + 0x1FC, NULL);
}

void FUN_0041c268(char* self) {
    FUN_004d196c(self, self + 0x1FC, NULL);
}

void FUN_004253f4(char* self) {
    FUN_004d196c(self, self + 0x28C, NULL);
}

void FUN_004d67d0(char* self) {
    FUN_004d196c(self, self + 0x204, NULL);
}
}
