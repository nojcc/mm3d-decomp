/* armcc 5.04 b82 matched TU. */
/* FUN_00124df0 (0x124DF0): wakes a thread and waits for it to end, when FUN_0012f8f4 and FUN_0012da10 allow it, then
 * calls slot 2 of the object at +0x18. No assert string names the file, so the name is a placeholder. Written from the
 * game's code. */
#include "global.h"
#include "grezzo/class_0063bc30.h"
#include "grezzo/os_scoped_lock.h"
#include "sdk/applet.h"

extern "C" {

bool FUN_0012da10(Unk124DF0* self); // 0x12DA10
bool FUN_0012f8f4(void);            // 0x12F8F4
void FUN_001320a0(void* thread);    // 0x1320A0

s32 FUN_00124df0(Unk124DF0* self) {
    if (FUN_0012f8f4() && FUN_0012da10(self)) {
        FUN_0013d300();
        FUN_0012f814(1);
        FUN_0017a82c(&self->unk_0C);
        FUN_00192c40(&self->lock);
        FUN_001320a0(self->unk_14);
        if (self->unk_18 != NULL) {
            self->unk_18->vfunc_08();
        }
        return true;
    }
    return false;
}
}
