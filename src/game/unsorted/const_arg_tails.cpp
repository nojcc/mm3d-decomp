/* armcc 5.04 b82 matched TU. */
/* Passes a small constant and tails. No assert string names the file.
 * FUN_0012c6a8 is given gLayoutDrawManager and one of its queues; FUN_0012c6a0 passes the touch screen's map's. */
#include "global.h"
#include "z3Dlayout.h"

extern "C" {

void FUN_005c46bc(void* self, uint32_t mode);

void FUN_001129a4(LayoutDrawManager* self) {
    FUN_0012c6a8(self, 7);
}

void FUN_00120be8(LayoutDrawManager* self) {
    FUN_0012c6a8(self, 0);
}

void FUN_00120bf0(LayoutDrawManager* self) {
    FUN_0012c6a8(self, 1);
}

void FUN_00120bf8(LayoutDrawManager* self) {
    FUN_0012c6a8(self, 2);
}

void FUN_00120c00(LayoutDrawManager* self) {
    FUN_0012c6a8(self, 5);
}

void FUN_00120c08(LayoutDrawManager* self) {
    FUN_0012c6a8(self, 3);
}

void FUN_00120c10(LayoutDrawManager* self) {
    FUN_0012c6a8(self, 4);
}

void FUN_005c4d0c(void* self) {
    FUN_005c46bc(self, 2);
}

void FUN_005e5260(struct Unk63BBB4* self) {
    FUN_005e4f24(self, 1);
}

void FUN_005eae08(struct Unk63BCE4* self) {
    FUN_005eac24(self, 1);
}

void FUN_0012c6a0(LayoutDrawManager* self) {
    FUN_0012c6a8(self, LAYOUT_DRAW_QUEUE_TOUCH);
}
}
